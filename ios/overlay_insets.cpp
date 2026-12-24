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
 * iOS: room for overlays at the rounded screen corners and the camera
 * housing.
 */

#include <algorithm>
#include <cmath>

#include <QGuiApplication>
#include <QScreen>
#include <QWidget>
#include <QWindow>

#include <wx/window.h>

#include "ios_gui_hooks.h"

// The corner is taken as a circle with a radius equal to the largest of the
// left, right and top safe area margins. The camera housing (notch or Dynamic
// Island) is taken to span the middle half of the screen height, on the side
// where its safe area margin is. Both are approximations: iOS does not give
// the shape of the screen.
int ocpnios_OverlayInsetLeft(wxWindow* canvas, int top, int bottom) {
  QWidget* cw = canvas ? canvas->GetHandle() : nullptr;
  QWindow* qw = cw && cw->window() ? cw->window()->windowHandle() : nullptr;
  QScreen* screen = qw ? qw->screen() : nullptr;
  if (!qw || !screen) return 0;
  const QRect sg = screen->geometry();
  const QMargins safe = qw->safeAreaMargins();
  const int h = sg.height();
  const int y0 =
      std::max(cw->mapToGlobal(QPoint(0, top)).y() - sg.top(), safe.top());
  const int y1 = std::min(cw->mapToGlobal(QPoint(0, bottom)).y() - sg.top(),
                          h - safe.bottom());
  // How far the canvas already is from the left screen edge.
  const int gap = cw->mapToGlobal(QPoint(0, 0)).x() - sg.left();

  int need = 0;
  if (screen->orientation() == Qt::InvertedLandscapeOrientation &&
      safe.left() > 0 && y1 > h / 4 && y0 < h * 3 / 4)
    need = safe.left();

  // Horizontal reach of the corner at distance d from the top or bottom
  // edge, plus 4 pixels so that a sharp box corner does not touch the curve.
  const double r = std::max({safe.left(), safe.right(), safe.top()});
  auto corner = [r](double d) {
    if (d >= r) return 0.0;
    const double a = r - std::max(0.0, d);
    const double x = r - std::sqrt(r * r - a * a);
    return x < 1 ? 0.0 : x + 4;
  };
  need = std::max(
      need, static_cast<int>(std::ceil(std::max(corner(y0), corner(h - y1)))));
  return std::max(0, need - std::max(0, gap));
}
