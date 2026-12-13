/**************************************************************************
 *   Copyright (C) 2010 by Jean-Eudes Onfray                               *
 *   Copyright (C) 2010 by David S. Register                               *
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
 **************************************************************************/

/**
 * \file
 *
 * Dashboard instrument implementation
 */

#include <wx/wxprec.h>

#include <cmath>
#ifdef __OCPN__IOS__
#include <algorithm>
#include <cstring>
#include <initializer_list>
#endif

#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

#ifdef __OCPN__IOS__
#include <QVariant>
#include <QWidget>
#endif

#include "instrument.h"

#ifdef __ANDROID__
#include "qdebug.h"
#endif

// ColorScheme ... Try only make a simple darker in Night mode. this could be
// made better.
extern PI_ColorScheme aktuellColorScheme;

#ifdef __OCPN__IOS__
// The dashboard colours of OpenCPN's day, dusk and night tables
// (user_colors.cpp). The plugin API only gives the colour of the current
// scheme.
struct IosSchemeColour {
  const char* name;
  unsigned char rgb[3][3];  // day, dusk, night
};
static const IosSchemeColour kIosSchemeColours[] = {
    {"DASHB", {{255, 255, 255}, {77, 77, 77}, {0, 0, 0}}},
    {"DASHL", {{175, 175, 175}, {54, 54, 54}, {20, 20, 20}}},
    {"DASHN", {{200, 120, 0}, {100, 50, 0}, {17, 80, 56}}},
    {"BLUE3", {{0, 0, 255}, {0, 0, 128}, {0, 0, 40}}},
};

// A saved colour that is one of the scheme colours `names` in any scheme is a
// default: it follows the current scheme. A colour of the user's own stays.
static bool IosStandardColour(const wxColour& co,
                              std::initializer_list<const char*> names,
                              wxColour* current) {
  if (!co.IsOk()) return false;
  for (const char* name : names)
    for (const IosSchemeColour& sc : kIosSchemeColours) {
      if (strcmp(sc.name, name)) continue;
      for (const auto& rgb : sc.rgb)
        if (co.Red() == rgb[0] && co.Green() == rgb[1] && co.Blue() == rgb[2]) {
          GetGlobalColor(name, current);
          return true;
        }
    }
  return false;
}
#endif

wxColour GetColourSchemeBackgroundColour(wxColour co) {
  wxColour ret_val = co;
#ifdef __OCPN__IOS__
  if (IosStandardColour(co, {"DASHB", "DASHL"}, &ret_val)) return ret_val;
#endif
#if wxCHECK_VERSION(3, 1, 6)
  unsigned int red = co.GetRed();
  unsigned int Green = co.GetGreen();
  unsigned int Blue = co.GetBlue();
#else
  unsigned int red = co.Red();
  unsigned int Green = co.Green();
  unsigned int Blue = co.Blue();
#endif
  switch (aktuellColorScheme) {
    case PI_GLOBAL_COLOR_SCHEME_RGB:
      break;
    case PI_GLOBAL_COLOR_SCHEME_DAY:
      break;
    case PI_GLOBAL_COLOR_SCHEME_DUSK:
      red *= .8;
      Green *= .8;
      Blue *= .8;
      ret_val = wxColour(red, Green, Blue);
      break;
    case PI_GLOBAL_COLOR_SCHEME_NIGHT:
      red *= .5;
      Green *= .5;
      Blue *= .5;
      ret_val = wxColour(red, Green, Blue);
      break;
    default:
      break;
  }
  return ret_val;
}

wxColour GetColourSchemeFont(wxColour co) {
  wxColour ret_val = co;
#if wxCHECK_VERSION(3, 1, 6)
  unsigned int red = co.GetRed();
  unsigned int Green = co.GetGreen();
  unsigned int Blue = co.GetBlue();
#else
  unsigned int red = co.Red();
  unsigned int Green = co.Green();
  unsigned int Blue = co.Blue();
#endif
  switch (aktuellColorScheme) {
    case PI_GLOBAL_COLOR_SCHEME_RGB:
      break;
    case PI_GLOBAL_COLOR_SCHEME_DAY:
      break;
    case PI_GLOBAL_COLOR_SCHEME_DUSK:
      red *= .8;
      Green *= .8;
      Blue *= .8;
      // if (red + Green + Blue < 10) {
      //   red = Green = Blue = 50;
      // }
      ret_val = wxColour(red, Green, Blue);
      break;
    case PI_GLOBAL_COLOR_SCHEME_NIGHT:
      red *= .5;
      Green *= .5;
      Blue *= .5;
      if (red + Green + Blue < 10) {
        red = Green = Blue = 50;
      }
      ret_val = wxColour(red, Green, Blue);
      break;
    default:
      break;
  }
  return ret_val;
}

#ifdef __OCPN__IOS__
// A grey `distance` luminance levels from the background (DASHB), on the side
// of `value`. The night filter of the iOS layer maps luminance by its distance
// from DASHB: up to DASHL about as it is, from DASHL to the values stretched to
// the full red.
static wxColour IosNightGrey(const wxColour& value, int distance) {
  auto lum = [](const wxColour& c) {
    return (c.Red() * 77 + c.Green() * 150 + c.Blue() * 29) >> 8;
  };
  wxColour bg;
  GetGlobalColor("DASHB", &bg);
  const int b = lum(bg);
  const int g =
      std::clamp(lum(value) < b ? b - distance : b + distance, 0, 255);
  return wxColour(g, g, g);
}

// Dusk and night: the colour of the values, or for a second line a clear step
// below: a grey 39 luminance levels from the background (DASHB) on the side of
// the values. The night filter of the iOS layer stretches luminance between
// DASHL and the values to the full red; 39 comes out at about two thirds.
static wxColour IosNightLineColour(InstrumentProperties* properties,
                                   bool second) {
  const wxColour value =
      GetColourSchemeFont(properties ? properties->m_DataFont.GetColour()
                                     : g_pFontData->GetColour());
  if (!second) return value;
  return IosNightGrey(value, 39);
}
#endif

wxColour GetNeedleColour(InstrumentProperties* properties, bool second) {
  const wxColour chosen = properties
                              ? (second ? properties->m_Arrow_Second_Colour
                                        : properties->m_Arrow_First_Colour)
                              : wxColour();
#ifdef __OCPN__IOS__
  // Dusk and night: a needle in its standard colour is as bright as the values
  // (the second one a step lower), so both stay readable on the dark dial.
  // A saved needle colour that is the standard one of any scheme follows the
  // current scheme (only here: a font colour may be blue on purpose).
  wxColour standard;
  const bool isStandard =
      !properties ||
      IosStandardColour(chosen, {second ? "BLUE3" : "DASHN"}, &standard);
  const bool night = aktuellColorScheme == PI_GLOBAL_COLOR_SCHEME_DUSK ||
                     aktuellColorScheme == PI_GLOBAL_COLOR_SCHEME_NIGHT;
  if (night && isStandard) {
    return IosNightLineColour(properties, second);
  }
  if (properties && isStandard) return standard;
#endif
  if (properties) return GetColourSchemeFont(chosen);
  wxColour cl;
  GetGlobalColor(second ? "BLUE3" : "DASHN", &cl);
  return cl;
}

wxColour GetHistoryLineColour(InstrumentProperties* properties,
                              const wxColour& fixed, bool second) {
#ifdef __OCPN__IOS__
  // The history graphs draw fixed red and blue lines, nearly gone at dusk.
  if (aktuellColorScheme == PI_GLOBAL_COLOR_SCHEME_DUSK ||
      aktuellColorScheme == PI_GLOBAL_COLOR_SCHEME_NIGHT) {
    const wxColour c = IosNightLineColour(properties, second);
    return wxColour(c.Red(), c.Green(), c.Blue(), fixed.Alpha());
  }
#endif
  return fixed;
}

wxColour GetBoatColour(bool outline) {
#ifdef __OCPN__IOS__
  // The boat in the wind instruments was drawn in DASH1, which the night filter
  // makes as bright as the values: a full red area under the needles. At dusk
  // and night a dim area with a somewhat brighter outline, both well below the
  // second needle (distance 39).
  if (aktuellColorScheme == PI_GLOBAL_COLOR_SCHEME_DUSK ||
      aktuellColorScheme == PI_GLOBAL_COLOR_SCHEME_NIGHT)
    return IosNightGrey(GetColourSchemeFont(g_pFontData->GetColour()),
                        outline ? 28 : 12);
#endif
  wxColour cl;
  GetGlobalColor(outline ? "DASH2" : "DASH1", &cl);
  return cl;
}

#ifdef __OCPN__IOS__
// iOS style for the instrument title: instead of a grey bar with italic text, a
// header like above an iOS list: upright semibold grey text with some padding
// and a thin line above each instrument.
const int kIosTitlePad = 3;

static wxFont IosTitleFont(wxFont f) {
  // At least 11 pt: the 10 pt default was too small to read on a phone in a
  // moving boat. A larger size chosen by the user is kept.
  if (f.GetPointSize() < 11) f.SetPointSize(11);
  if (f.GetStyle() == wxFONTSTYLE_ITALIC) f.SetStyle(wxFONTSTYLE_NORMAL);
  if (f.GetWeight() < wxFONTWEIGHT_SEMIBOLD) f.SetWeight(wxFONTWEIGHT_SEMIBOLD);
  return f;
}

// Grey like iOS secondaryLabel, per color scheme as dark as the text in
// OpenCPN's own bars. A custom (non-black) title color set by the user is kept.
static wxColour IosTitleColour(const wxColour& chosen) {
  if (chosen.IsOk() && (chosen.Red() || chosen.Green() || chosen.Blue()))
    return GetColourSchemeFont(chosen);
  switch (aktuellColorScheme) {
    case PI_GLOBAL_COLOR_SCHEME_DUSK:
      return wxColour(141, 141, 147);
    case PI_GLOBAL_COLOR_SCHEME_NIGHT:
      return wxColour(90, 90, 90);
    default:
      return wxColour(109, 109, 114);
  }
}
#endif

#ifdef __OCPN__IOS__
IosPanelScale::IosPanelScale(wxWindow *window, InstrumentProperties *properties)
    : m_scale(1.0), m_before(g_iosPanelScale) {
  if (QWidget *q = window ? window->GetHandle() : nullptr) {
    const double s = q->property("ocpnios_panel_scale").toDouble();
    if (s > 0) m_scale = s;
  }
  if (m_scale == 1.0) return;
  // Not again for an object inside the life of another one.
  if (g_iosPanelScale == 1.0)
    for (wxFontData *font :
         {g_pFontTitle, g_pFontData, g_pFontLabel, g_pFontSmall, g_pUSFontTitle,
          g_pUSFontData, g_pUSFontLabel, g_pUSFontSmall})
      Scale(font);
  g_iosPanelScale = m_scale;
  if (!properties) return;
  for (wxFontData *font :
       {&properties->m_TitleFont, &properties->m_DataFont,
        &properties->m_LabelFont, &properties->m_SmallFont,
        &properties->m_USTitleFont, &properties->m_USDataFont,
        &properties->m_USLabelFont, &properties->m_USSmallFont})
    Scale(font);
}

IosPanelScale::~IosPanelScale() {
  for (auto it = m_saved.rbegin(); it != m_saved.rend(); ++it)
    *it->first = it->second;
  g_iosPanelScale = m_before;
}

void IosPanelScale::Scale(wxFontData *font) {
  if (!font) return;
  m_saved.emplace_back(font, *font);
  wxFont f = font->GetChosenFont();
  if (!f.IsOk()) return;
  f.SetFractionalPointSize(f.GetFractionalPointSize() * m_scale);
  font->SetChosenFont(f);
  wxFont g = font->GetInitialFont();
  if (!g.IsOk()) return;
  g.SetFractionalPointSize(g.GetFractionalPointSize() * m_scale);
  font->SetInitialFont(g);
}
#endif

//----------------------------------------------------------------
//
//    Generic DashboardInstrument Implementation
//
//----------------------------------------------------------------

DashboardInstrument::DashboardInstrument(wxWindow* pparent, wxWindowID id,
                                         wxString title, DASH_CAP cap_flag,
                                         InstrumentProperties* Properties)
    : wxControl(pparent, id, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE) {
  m_InstrumentSpacing = 0;
  m_DataTextHeight = 0;
  m_DataMargin = 0;
  m_DataTop = -1;
  m_TitleTop = 0;
  m_DataRightAlign = false;
  m_TitleRightAlign = false;
  m_title = title;
  m_Properties = Properties;
  m_cap_flag.set(cap_flag);
  m_popupWanted = false;

  wxWindow::SetBackgroundStyle(wxBG_STYLE_CUSTOM);
  SetDrawSoloInPane(false);
  InitTitleSize();
  wxWindow::Connect(
      wxEVT_ERASE_BACKGROUND,
      wxEraseEventHandler(DashboardInstrument::OnEraseBackground));
  wxWindow::Connect(wxEVT_PAINT,
                    wxPaintEventHandler(DashboardInstrument::OnPaint));

  //  On OSX, there is an orphan mouse event that comes from the automatic
  //  exEVT_CONTEXT_MENU synthesis on the main wxWindow mouse handler.
  //  The event goes to an instrument window (here) that may have been deleted
  //  by the preferences dialog.  Result is NULL deref. Solution:  Handle
  //  right-click here, and DO NOT skip() Strangely, this does not work for
  //  GTK... See: http://trac.wxwidgets.org/ticket/15417

#if defined(__WXOSX__) || defined(__WXQT__)
  Connect(wxEVT_RIGHT_DOWN,
          wxMouseEventHandler(DashboardInstrument::MouseEvent), NULL, this);
#endif

#ifdef HAVE_WX_GESTURE_EVENTS
  if (!EnableTouchEvents(wxTOUCH_PRESS_GESTURES)) {
    wxLogError("Failed to enable touch events on dashboard Instrument");
  }

  Bind(wxEVT_LONG_PRESS, &DashboardInstrument::OnLongPress, this);
  Bind(wxEVT_LEFT_UP, &DashboardInstrument::OnLeftUp, this);
#endif
}

#ifdef HAVE_WX_GESTURE_EVENTS
void DashboardInstrument::OnLongPress(wxLongPressEvent& event) {
  /* we defer the popup menu call upon the leftup event
  else the menu disappears immediately,
   */
  m_popupWanted = true;
}
#endif

void DashboardInstrument::OnLeftUp(wxMouseEvent& event) {
  wxPoint pos = event.GetPosition();

  if (!m_popupWanted) {
    wxMouseEvent ev(wxEVT_LEFT_UP);
    ev.m_x = pos.x;
    ev.m_y = pos.y;
    GetParent()->GetEventHandler()->AddPendingEvent(ev);
    return;
  }

  m_popupWanted = false;
  wxContextMenuEvent evtCtx(wxEVT_CONTEXT_MENU, this->GetId(),
                            this->ClientToScreen(event.GetPosition()));
  evtCtx.SetEventObject(this);
  GetParent()->GetEventHandler()->AddPendingEvent(evtCtx);
}

void DashboardInstrument::MouseEvent(wxMouseEvent& event) {
  if (event.GetEventType() == wxEVT_RIGHT_DOWN) {
    wxContextMenuEvent evtCtx(wxEVT_CONTEXT_MENU, this->GetId(),
                              this->ClientToScreen(event.GetPosition()));
    evtCtx.SetEventObject(this);
    GetParent()->GetEventHandler()->AddPendingEvent(evtCtx);
  }
}

CapType DashboardInstrument::GetCapacity() { return m_cap_flag; }
void DashboardInstrument::SetDrawSoloInPane(bool value) {
  m_drawSoloInPane = value;
}
void DashboardInstrument::OnEraseBackground(wxEraseEvent& WXUNUSED(evt)) {
  // intentionally empty
}

void DashboardInstrument::InitDataTextHeight(const wxString& sampleText,
                                             int& sampleWidth) {
  wxClientDC dc(this);
  wxFont f;

  if (m_Properties) {
    f = m_Properties->m_DataFont.GetChosenFont();
  } else {
    f = g_pFontData->GetChosenFont();
  }
  dc.GetTextExtent(sampleText, &sampleWidth, &m_DataTextHeight, nullptr,
                   nullptr, &f);
}

void DashboardInstrument::InitTitleSize() {
  wxClientDC dc(this);
  wxFont f;
  m_InstrumentSpacing = g_iInstrumentSpacing;

  if (m_Properties) {
    if (!m_Properties->m_Title.IsEmpty()) m_title = m_Properties->m_Title;
    f = m_Properties->m_TitleFont.GetChosenFont();
    if (m_Properties->m_InstrumentSpacing >= 0)
      m_InstrumentSpacing = m_Properties->m_InstrumentSpacing;
  } else {
    f = g_pFontTitle->GetChosenFont();
  }
#ifdef __OCPN__IOS__
  f = IosTitleFont(f);
#endif
  dc.GetTextExtent(m_title, &m_TitleWidth, &m_TitleHeight, nullptr, nullptr,
                   &f);
#ifdef __OCPN__IOS__
  m_TitleHeight += kIosTitlePad * 2;
#endif
}

void DashboardInstrument::InitTitleAndDataPosition(int drawHeight) {
  m_DataRightAlign = (g_DataAlignment & wxALIGN_RIGHT) != 0;
  m_DataMargin = g_iDataMargin;

  if (m_Properties) {
    if (m_Properties->m_DataAlignment != wxALIGN_INVALID)
      m_DataRightAlign = (m_Properties->m_DataAlignment & wxALIGN_RIGHT) != 0;
    if (m_Properties->m_DataMargin >= 0)
      m_DataMargin = m_Properties->m_DataMargin;
  }

  m_TitleRightAlign = (g_TitleAlignment & wxALIGN_RIGHT) != 0;
  m_TitleTop = static_cast<int>(m_DataTextHeight * g_TitleVerticalOffset);
  m_DataTop = m_TitleHeight;
  if ((g_TitleAlignment & wxALIGN_BOTTOM) != 0) {
    m_TitleTop = drawHeight + (m_DataTextHeight * g_TitleVerticalOffset);
    m_DataTop = 0;
  }
}

int DashboardInstrument::GetFullHeight(int drawHeight) {
  int h = m_TitleTop + m_TitleHeight + drawHeight + m_InstrumentSpacing;
  if ((g_TitleAlignment & wxALIGN_BOTTOM) != 0) {
    h = m_TitleTop + m_TitleHeight + m_InstrumentSpacing;
  }

  return h;
}

int DashboardInstrument::GetDataBottom(int clientHeight) {
  if ((g_TitleAlignment & wxALIGN_BOTTOM) != 0) {
    return clientHeight - m_TitleHeight - m_InstrumentSpacing - 3;
  }
  return clientHeight - m_InstrumentSpacing;
}

void DashboardInstrument::SetDataFont(wxGCDC* dc) {
  wxFont f;

  if (m_Properties) {
    f = m_Properties->m_DataFont.GetChosenFont();
    dc->SetFont((f));
    dc->SetTextForeground(
        GetColourSchemeFont(m_Properties->m_DataFont.GetColour()));
  } else {
    f = g_pFontData->GetChosenFont();
    dc->SetFont((f));
    dc->SetTextForeground(GetColourSchemeFont(g_pFontData->GetColour()));
  }
}

void DashboardInstrument::OnPaint(wxPaintEvent& WXUNUSED(event)) {
#ifdef __OCPN__IOS__
  const IosPanelScale scale(GetParent(), m_Properties);
#endif
  wxAutoBufferedPaintDC pdc(this);
  if (!pdc.IsOk()) {
    wxLogMessage(
        "DashboardInstrument::OnPaint() fatal: "
        "wxAutoBufferedPaintDC.IsOk() false.");
    return;
  }

  wxSize size = GetClientSize();
  if (size.x == 0 || size.y == 0) {
    wxLogMessage("DashboardInstrument::OnPaint() fatal: Zero size DC.");
    return;
  }

#if wxUSE_GRAPHICS_CONTEXT
  wxGCDC dc(pdc);
#else
  wxDC& dc(pdc);
#endif
  wxColour cl;
  if (m_Properties) {
    dc.SetBackground(
        GetColourSchemeBackgroundColour(m_Properties->m_DataBackgroundColour));
  } else {
    GetGlobalColor("DASHB", &cl);
    dc.SetBackground(cl);
  }
#ifdef __WXGTK__
  dc.SetBrush(cl);
  dc.SetPen(*wxTRANSPARENT_PEN);
  dc.DrawRectangle(0, 0, size.x, size.y);
#endif
  dc.Clear();

  Draw(&dc);

#ifdef __OCPN__IOS__
  if (!m_drawSoloInPane) {
    // Thin separator line above the instrument, then the header. Not above the
    // top instrument: the pane border is already there.
    if (GetPosition().y > 0) {
      GetGlobalColor("DASHL", &cl);
      dc.SetPen(wxPen(cl, 1));
      dc.DrawLine(0, 0, size.x, 0);
    }
    wxFont f =
        IosTitleFont(m_Properties ? m_Properties->m_TitleFont.GetChosenFont()
                                  : g_pFontTitle->GetChosenFont());
    dc.SetFont(f);
    dc.SetTextForeground(
        IosTitleColour(m_Properties ? m_Properties->m_TitleFont.GetColour()
                                    : g_pFontTitle->GetColour()));
    dc.SetBackgroundMode(wxBRUSHSTYLE_TRANSPARENT);
    const int ty = m_TitleTop + kIosTitlePad;
    if (m_TitleRightAlign)
      dc.DrawText(m_title, size.x - m_TitleWidth - g_iTitleMargin - 4, ty);
    else
      dc.DrawText(m_title, g_iTitleMargin + 4, ty);
  }
  return;
#endif

  if (!m_drawSoloInPane) {
    wxPen pen;
    pen.SetStyle(wxPENSTYLE_SOLID);
    if (m_Properties) {
      pen.SetColour(GetColourSchemeBackgroundColour(
          m_Properties->m_TitleBackgroundColour));
      dc.SetPen(pen);
      dc.SetBrush(GetColourSchemeBackgroundColour(
          m_Properties->m_TitleBackgroundColour));
    } else {
      GetGlobalColor("DASHL", &cl);
      pen.SetColour(cl);
      dc.SetPen(pen);
      dc.SetBrush(cl);
    }

    dc.DrawRoundedRectangle(0, m_TitleTop, size.x, m_TitleHeight, 3);
    wxFont f;
    if (m_Properties) {
      f = m_Properties->m_TitleFont.GetChosenFont();
      dc.SetFont(f);
      dc.SetTextForeground(
          GetColourSchemeFont(m_Properties->m_TitleFont.GetColour()));
      dc.SetTextBackground(GetColourSchemeBackgroundColour(
          m_Properties->m_TitleBackgroundColour));
    } else {
      f = g_pFontTitle->GetChosenFont();
      dc.SetFont(f);
      dc.SetTextForeground(GetColourSchemeFont(g_pFontTitle->GetColour()));
      GetGlobalColor("DASHL", &cl);
      dc.SetTextBackground(cl);
    }
    // GetGlobalColor("DASHF", &cl);
    // dc.SetTextForeground(cl);
    if (m_TitleRightAlign) {
      dc.DrawText(m_title,
                  GetClientSize().GetWidth() - m_TitleWidth - g_iTitleMargin,
                  m_TitleTop);
    } else {
      dc.DrawText(m_title, g_iTitleMargin, m_TitleTop);
    }
  }
}

//----------------------------------------------------------------
//
//    DashboardInstrument_Simple Implementation
//
//----------------------------------------------------------------

DashboardInstrument_Single::DashboardInstrument_Single(
    wxWindow* pparent, wxWindowID id, wxString title,
    InstrumentProperties* Properties, DASH_CAP cap_flag, wxString format)
    : DashboardInstrument(pparent, id, title, cap_flag, Properties) {
  m_format = format;
  m_data = "---";
}

wxSize DashboardInstrument_Single::GetSize(int orient, wxSize hint) {
  InitTitleSize();
  int w;
  InitDataTextHeight("000", w);

  int drawHeight =
      static_cast<int>(m_DataTextHeight * (1 + g_TitleVerticalOffset));
  InitTitleAndDataPosition(drawHeight);
  int h = GetFullHeight(drawHeight);

  if (orient == wxHORIZONTAL) {
    return wxSize(wxMax(w + m_DataMargin, DefaultWidth), wxMax(hint.y, h));
  } else {
    return wxSize(wxMax(hint.x, wxMax(w + m_DataMargin, DefaultWidth)), h);
  }
}

void DashboardInstrument_Single::Draw(wxGCDC* dc) {
  SetDataFont(dc);

  int x1;
  if (m_DataMargin < 0)
    m_DataMargin = m_TitleHeight;  // Use default, if not initialized properly
  x1 = m_DataMargin;

  if (m_DataRightAlign) {
    int w, h;
    dc->GetTextExtent(m_data, &w, &h, nullptr, nullptr);
    x1 = GetClientSize().GetWidth() - w - m_DataMargin;
  }

  dc->DrawText(m_data, x1, m_DataTop);
}

void DashboardInstrument_Single::SetData(DASH_CAP st, double data,
                                         wxString unit) {
  if (m_cap_flag.test(st)) {
    if (!std::isnan(data)) {
      bool showUnit =
          (m_Properties ? (m_Properties->m_ShowUnit == 1) : g_bShowUnit);
      wxString format =
          (m_Properties && m_Properties->m_Format != "" ? m_Properties->m_Format
                                                        : m_format);
      if (unit == "C")
        m_data = wxString::Format(format, data) +
                 (showUnit ? DEGREE_SIGN + "C" : "");
      else if (unit == "\u00B0")
        m_data = wxString::Format(format, data) + (showUnit ? DEGREE_SIGN : "");
      else if (unit == "\u00B0T")
        m_data = wxString::Format(format, data) +
                 (showUnit ? DEGREE_SIGN + _(" true") : "");
      else if (unit == "\u00B0M")
        m_data = wxString::Format(format, data) +
                 (showUnit ? DEGREE_SIGN + _(" mag") : "");
      else if (unit == "\u00B0L")
        m_data = ">" + wxString::Format(format, data) +
                 (showUnit ? DEGREE_SIGN : "");
      else if (unit == "\u00B0R")
        m_data = wxString::Format(format, data) +
                 (showUnit ? DEGREE_SIGN + "<" : "");
      else if (unit == "N")  // Knots
        m_data = wxString::Format(format, data) + (showUnit ? " Kts" : "");
      /* maybe in the future ...
                      else if (unit == "M") // m/s
                        m_data = wxString::Format(m_format, data)+" m/s";
                      else if (unit == "K") // km/h
                        m_data = wxString::Format(m_format, data)+" km/h";
       ... to be completed
       */
      else
        m_data = wxString::Format(format, data) + (showUnit ? " " + unit : "");
    } else
      m_data = "---";

    Refresh();
  }
}

//----------------------------------------------------------------
//
//    DashboardInstrument_Position Implementation
//
//----------------------------------------------------------------

DashboardInstrument_Position::DashboardInstrument_Position(
    wxWindow* pparent, wxWindowID id, wxString title,
    InstrumentProperties* Properties, DASH_CAP cap_flag1, DASH_CAP cap_flag2)
    : DashboardInstrument(pparent, id, title, cap_flag1, Properties) {
  m_cap_flag.set(cap_flag2);

  m_data1 = "---";
  m_data2 = "---";
  m_cap_flag1 = cap_flag1;
  m_cap_flag2 = cap_flag2;
}

wxSize DashboardInstrument_Position::GetSize(int orient, wxSize hint) {
  InitTitleSize();
  int w;
  InitDataTextHeight("000  00.0000 W", w);

  int drawHeight = static_cast<int>(m_DataTextHeight * 2 +
                                    m_DataTextHeight * g_TitleVerticalOffset);
  InitTitleAndDataPosition(drawHeight);
  int h = GetFullHeight(drawHeight);

  if (orient == wxHORIZONTAL) {
    return wxSize(wxMax(w + m_DataMargin, DefaultWidth), wxMax(hint.y, h));
  } else {
    return wxSize(wxMax(hint.x, wxMax(w + m_DataMargin, DefaultWidth)), h);
  }
}

void DashboardInstrument_Position::Draw(wxGCDC* dc) {
  SetDataFont(dc);

  int x1, x2;
  x1 = x2 = m_DataMargin;

  if (m_DataRightAlign) {
    int w, h;
    dc->GetTextExtent(m_data1, &w, &h, nullptr, nullptr);
    x1 = GetClientSize().GetWidth() - w - m_DataMargin;
    dc->GetTextExtent(m_data2, &w, &h, nullptr, nullptr);
    x2 = GetClientSize().GetWidth() - w - m_DataMargin;
  }

  dc->DrawText(m_data1, x1, m_DataTop);
  dc->DrawText(m_data2, x2, m_DataTop + m_DataTextHeight);
}

void DashboardInstrument_Position::SetData(DASH_CAP st, double data,
                                           wxString unit) {
  if (std::isnan(data)) return;
  if (st == m_cap_flag1) {
    m_data1 = toSDMM(1, data);
    m_data1[0] = ' ';
  } else if (st == m_cap_flag2) {
    m_data2 = toSDMM(2, data);
  } else
    return;
  Refresh();
}

/**************************************************************************/
/*          Some assorted utilities                                       */
/**************************************************************************/

wxString toSDMM(int NEflag, double a) {
  short neg = 0;
  int d;
  long m;

  if (a < 0.0) {
    a = -a;
    neg = 1;
  }
  d = (int)a;
  m = (long)((a - (double)d) * 60000.0);

  if (neg) d = -d;

  wxString s;

  if (!NEflag)
    s.Printf("%d %02ld.%03ld'", d, m / 1000, m % 1000);
  else {
    if (NEflag == 1) {
      char c = 'N';

      if (neg) {
        d = -d;
        c = 'S';
      }

      s.Printf("%03d %02ld.%03ld %c", d, m / 1000, (m % 1000), c);
    } else if (NEflag == 2) {
      char c = 'E';

      if (neg) {
        d = -d;
        c = 'W';
      }
      s.Printf("%03d %02ld.%03ld %c", d, m / 1000, (m % 1000), c);
    }
  }
  return s;
}
