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
 * Functions of the iOS app layer (ios/) that the GUI calls with GUI types.
 * See model/ios_hooks.h for the others.
 */

#ifndef IOS_GUI_HOOKS_H_
#define IOS_GUI_HOOKS_H_

#ifdef __OCPN__IOS__

#include <vector>

class ChartCanvas;
class wxAuiManager;
class wxCheckBox;
class wxSizer;
class wxSizerFlags;
class wxWindow;

void ocpnios_FloatPluginPanes(wxAuiManager* mgr);

/**
 * Add to the chart Display Options (CanvasOptions) the toggles that other
 * platforms have in the menu bar: to display_box for the chart display and
 * to ais_box for AIS, with parent panel. Returns the new check boxes, for
 * the dialog to connect.
 */
std::vector<wxCheckBox*> ocpnios_CanvasOptionsCreate(wxWindow* panel,
                                                     wxSizer* display_box,
                                                     wxSizer* ais_box,
                                                     const wxSizerFlags& flags);
/** Set the toggles of ocpnios_CanvasOptionsCreate() in dialog. */
void ocpnios_CanvasOptionsRefresh(wxWindow* dialog, ChartCanvas* canvas);
/**
 * Apply the toggles of ocpnios_CanvasOptionsCreate() in dialog. Returns
 * true if the chart must be redrawn.
 */
bool ocpnios_CanvasOptionsApply(wxWindow* dialog, ChartCanvas* canvas);

#endif  // __OCPN__IOS__

#endif  // IOS_GUI_HOOKS_H_
