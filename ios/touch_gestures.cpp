/**************************************************************************
 *   Copyright (C) 2026 by Xander Burchartz                                *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, see <https://www.gnu.org/licenses/>. *
 ***************************************************************************/

/**
 * \file
 *
 * iOS: pinch and long press on the chart.
 *
 * Under wxQt on iOS a pinch on the chart gives a zoom gesture start and end,
 * but no zoom factor, and a long press gives nothing. An event filter on the
 * Qt application follows the touches and sends:
 * - a pinch as wxZoomGestureEvents (start, updates, end) to the OpenGL chart
 *   window, with the zoom factor relative to the start and the position
 *   between the fingers. Only the first two fingers count. The Qt gesture
 *   events on the chart are dropped;
 * - a long press on the chart as a posted wxEVT_LEFT_UP, as
 *   ChartCanvas::OnLongPress() posts it, and a posted wxEVT_RIGHT_DOWN, which
 *   OnLongPress() passes to MouseEvent() directly in touch mode.
 * During a pinch all mouse moves of the application are dropped: iOS makes
 * them from the first finger, and the chart would pan at the same time.
 */

#include "gl_headers.h"  // Must come before anything using GL stuff

#include <algorithm>

#include <QApplication>
#include <QEvent>
#include <QLineF>
#include <QTimer>
#include <QTouchEvent>
#include <QWidget>

#include <wx/event.h>
#include <wx/weakref.h>
#include <wx/window.h>

#include "chcanv.h"
#include "gl_chart_canvas.h"

namespace {

// Distances in logical pixels, times in milliseconds, close to the iOS
// defaults.
constexpr double kMinPinchDist = 20.0;  // fingers closer: no pinch yet
constexpr double kMinFactor = 0.05;
constexpr double kMaxFactor = 20.0;
constexpr double kTapSlop = 12.0;  // largest move of a long press
constexpr int kLongPressMs = 500;

// The chart canvas that widget is in, if any.
ChartCanvas* CanvasOf(QWidget* widget) {
  for (QWidget* w = widget; w; w = w->parentWidget()) {
    wxWindow* win = wxWindow::QtRetrieveWindowPointer(w);
    if (!win) continue;
    for (; win && !win->IsTopLevel(); win = win->GetParent())
      if (auto* canvas = dynamic_cast<ChartCanvas*>(win)) return canvas;
    return nullptr;
  }
  return nullptr;
}

// The chart canvas under global, if any.
ChartCanvas* CanvasAt(const QPointF& global) {
  return CanvasOf(QApplication::widgetAt(global.toPoint()));
}

// The position of global in the logical pixels of win.
wxPoint LocalPos(wxWindow* win, const QPointF& global) {
  const QPoint p = win->GetHandle()->mapFromGlobal(global.toPoint());
  return wxPoint(p.x(), p.y());
}

void PostMouse(ChartCanvas* canvas, const wxPoint& pos, wxEventType type) {
  wxMouseEvent ev(type);
  ev.SetEventObject(canvas);
  ev.SetId(canvas->GetId());
  ev.m_x = pos.x;
  ev.m_y = pos.y;
  wxPostEvent(canvas, ev);
}

// The touch points that are down, without the ones released in this event.
QList<QEventPoint> ActivePoints(const QTouchEvent* touch) {
  QList<QEventPoint> active;
  for (const QEventPoint& p : touch->points())
    if (p.state() != QEventPoint::State::Released) active.append(p);
  return active;
}

class TouchGestures : public QObject {
public:
  using QObject::QObject;

protected:
  bool eventFilter(QObject* obj, QEvent* ev) override {
    switch (ev->type()) {
      case QEvent::TouchBegin:
      case QEvent::TouchUpdate:
        // Followed on the QWindow: the updates of a touch reach only the
        // window, not the widget under the fingers.
        if (obj->isWindowType() && !obj->isWidgetType()) {
          auto* touch = static_cast<QTouchEvent*>(ev);
          const QList<QEventPoint> points = ActivePoints(touch);
          if (points.isEmpty()) break;
          LongPressTouch(touch->type() == QEvent::TouchBegin, points);
          Pinch(points);
        }
        break;
      case QEvent::TouchEnd:
      case QEvent::TouchCancel:
        if (m_pinching) EndPinch();
        if (m_longTimer) m_longTimer->stop();
        m_pressCanvas = nullptr;
        break;
      case QEvent::MouseButtonRelease:
        if (m_pinching) EndPinch();
        break;
      case QEvent::MouseMove:
        if (m_pinching) return true;
        break;
      case QEvent::Gesture:
      case QEvent::GestureOverride:
        if (obj->isWidgetType() && CanvasOf(static_cast<QWidget*>(obj)))
          return true;
        break;
      default:
        break;
    }
    return QObject::eventFilter(obj, ev);
  }

private:
  void LongPressTouch(bool begin, const QList<QEventPoint>& points) {
    if (points.size() >= 2) {
      m_pressCanvas = nullptr;
      if (m_longTimer) m_longTimer->stop();
      return;
    }
    const QPointF pos = points[0].globalPosition();
    if (begin) {
      m_pressCanvas = CanvasAt(pos);
      if (!m_pressCanvas) return;
      m_pressStart = pos;
      if (!m_longTimer) {
        m_longTimer = new QTimer(this);
        m_longTimer->setSingleShot(true);
        connect(m_longTimer, &QTimer::timeout, this, [this] { LongPress(); });
      }
      m_longTimer->start(kLongPressMs);
    } else if (m_pressCanvas && QLineF(pos, m_pressStart).length() > kTapSlop) {
      m_pressCanvas = nullptr;
      m_longTimer->stop();
    }
  }

  void LongPress() {
    ChartCanvas* canvas = m_pressCanvas;
    m_pressCanvas = nullptr;
    if (!canvas || m_pinching || !canvas->GetHandle()) return;
    // The left button up first, so that the chart does not stay in a drag,
    // then the right button down that opens the menu.
    // ChartCanvas::OnLongPress() posts the left button up and passes the right
    // button down to MouseEvent() directly; here both are posted, so that the
    // menu does not open inside this timer callback.
    const wxPoint pos = LocalPos(canvas, m_pressStart);
    PostMouse(canvas, pos, wxEVT_LEFT_UP);
    PostMouse(canvas, pos, wxEVT_RIGHT_DOWN);
  }

  void Pinch(const QList<QEventPoint>& points) {
    if (points.size() < 2) {
      if (m_pinching) EndPinch();
      return;
    }
    const QPointF a = points[0].globalPosition();
    const QPointF b = points[1].globalPosition();
    const double dist = QLineF(a, b).length();
    const QPointF center = (a + b) / 2.0;
    if (!m_pinching) {
      if (dist < kMinPinchDist) return;
      // Only the OpenGL chart window handles wxEVT_GESTURE_ZOOM.
      ChartCanvas* canvas = CanvasAt(center);
      if (!canvas || !canvas->GetglCanvas()) return;
      m_pinchCanvas = canvas;
      m_pinching = true;
      m_startDist = dist;
      SendZoom(center, 1.0, true, false);
    } else {
      SendZoom(center, std::clamp(dist / m_startDist, kMinFactor, kMaxFactor),
               false, false);
    }
  }

  void EndPinch() {
    m_pinching = false;
    SendZoom(m_lastCenter, m_lastFactor, false, true);
    m_pinchCanvas = nullptr;
  }

  void SendZoom(const QPointF& global, double factor, bool start, bool end) {
    m_lastCenter = global;
    m_lastFactor = factor;
    ChartCanvas* canvas = m_pinchCanvas;
    wxWindow* win = canvas ? canvas->GetglCanvas() : nullptr;
    if (!win || !win->GetHandle()) return;
    // The handler takes the position in the physical pixels of the canvas.
    const wxPoint local = LocalPos(win, global);
    const double scale = canvas->GetDisplayScale();
    wxZoomGestureEvent evt(win->GetId());
    evt.SetEventObject(win);
    evt.SetPosition(
        wxPoint(wxRound(local.x * scale), wxRound(local.y * scale)));
    evt.SetZoomFactor(factor);
    if (start) evt.SetGestureStart();
    if (end) evt.SetGestureEnd();
    win->GetEventHandler()->ProcessEvent(evt);
  }

  wxWeakRef<ChartCanvas> m_pressCanvas;
  QPointF m_pressStart;
  QTimer* m_longTimer = nullptr;

  bool m_pinching = false;
  wxWeakRef<ChartCanvas> m_pinchCanvas;
  double m_startDist = 1.0;
  QPointF m_lastCenter;
  double m_lastFactor = 1.0;
};

void InstallTouchGestures() {
  if (QCoreApplication* app = QCoreApplication::instance())
    app->installEventFilter(new TouchGestures(app));
}

}  // namespace

Q_COREAPP_STARTUP_FUNCTION(InstallTouchGestures)
