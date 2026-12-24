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
 * iOS: the menu bar toggles for the chart display and AIS in the chart
 * Display Options.
 */

#include "gl_headers.h"  // Must come before anything using GL stuff

#include <wx/wx.h>

#include "model/ais_state_vars.h"
#include "model/config_vars.h"

#include "chcanv.h"
#include "ios_gui_hooks.h"
#include "top_frame.h"

namespace {

const char* const kNavobjects = "ocpnios_navobjects";
const char* const kChartBar = "ocpnios_chartbar";
const char* const kHideMoored = "ocpnios_hide_moored";
const char* const kAisTracks = "ocpnios_ais_tracks";
const char* const kCpaDialog = "ocpnios_cpa_dialog";
const char* const kCpaSound = "ocpnios_cpa_sound";
const char* const kCpaWarn = "ocpnios_cpa_warn";

wxCheckBox* Find(wxWindow* dialog, const char* name) {
  return dialog ? dynamic_cast<wxCheckBox*>(dialog->FindWindow(name)) : nullptr;
}

}  // namespace

std::vector<wxCheckBox*> ocpnios_CanvasOptionsCreate(
    wxWindow* panel, wxSizer* display_box, wxSizer* ais_box,
    const wxSizerFlags& flags) {
  std::vector<wxCheckBox*> boxes;
  auto add = [&](wxSizer* box, const char* name, const wxString& label) {
    auto* cb = new wxCheckBox(panel, wxID_ANY, label, wxDefaultPosition,
                              wxDefaultSize, 0, wxDefaultValidator, name);
    box->Add(cb, flags);
    boxes.push_back(cb);
  };
  add(display_box, kNavobjects, _("Show Navobjects"));
  add(display_box, kChartBar, _("Show Chart Bar"));
  add(ais_box, kHideMoored, _("Hide Moored AIS Targets"));
  add(ais_box, kAisTracks, _("Show AIS Target Tracks"));
  add(ais_box, kCpaDialog, _("Show CPA Alert Dialogs"));
  add(ais_box, kCpaSound, _("Sound CPA Alarms"));
  add(ais_box, kCpaWarn, _("Show CPA Warnings"));
  return boxes;
}

void ocpnios_CanvasOptionsRefresh(wxWindow* dialog, ChartCanvas* canvas) {
  wxCheckBox* navobjects = Find(dialog, kNavobjects);
  if (!navobjects || !canvas) return;
  navobjects->SetValue(canvas->m_bShowNavobjects);
  Find(dialog, kChartBar)->SetValue(g_bShowChartBar);
  Find(dialog, kHideMoored)->SetValue(g_bHideMoored);
  Find(dialog, kAisTracks)->SetValue(g_bAISShowTracks);
  Find(dialog, kCpaDialog)->SetValue(g_bAIS_CPA_Alert);
  wxCheckBox* sound = Find(dialog, kCpaSound);
  sound->SetValue(g_bAIS_CPA_Alert_Audio);
  sound->Enable(g_bAIS_CPA_Alert);
  Find(dialog, kCpaWarn)->SetValue(g_bCPAWarn);
}

// As the menu bar items on other platforms (MyFrame::OnToolLeftClick).
bool ocpnios_CanvasOptionsApply(wxWindow* dialog, ChartCanvas* canvas) {
  wxCheckBox* navobjects = Find(dialog, kNavobjects);
  if (!navobjects || !canvas) return false;
  bool redraw = false;
  if (navobjects->GetValue() != canvas->m_bShowNavobjects) {
    canvas->m_bShowNavobjects = navobjects->GetValue();
    redraw = true;
  }
  if (Find(dialog, kChartBar)->GetValue() != g_bShowChartBar)
    top_frame::Get()->ToggleChartBar(canvas);
  if (Find(dialog, kHideMoored)->GetValue() != g_bHideMoored) {
    g_bHideMoored = !g_bHideMoored;
    redraw = true;
  }
  if (Find(dialog, kAisTracks)->GetValue() != g_bAISShowTracks) {
    g_bAISShowTracks = !g_bAISShowTracks;
    redraw = true;
  }
  g_bAIS_CPA_Alert = Find(dialog, kCpaDialog)->GetValue();
  g_bAIS_CPA_Alert_Audio = Find(dialog, kCpaSound)->GetValue();
  // As ChartCanvas::ToggleCPAWarn(), without its message.
  if (Find(dialog, kCpaWarn)->GetValue() != g_bCPAWarn) {
    g_bCPAWarn = !g_bCPAWarn;
    g_bTCPA_Max = g_bCPAWarn;
    redraw = true;
  }
  return redraw;
}
