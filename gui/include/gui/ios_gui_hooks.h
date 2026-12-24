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
 * Functions of the iOS app layer that the GUI calls with GUI types. See
 * model/ios_hooks.h for the others.
 */

#ifndef IOS_GUI_HOOKS_H_
#define IOS_GUI_HOOKS_H_

#ifdef __OCPN__IOS__

class wxAuiManager;
class wxCheckBox;
class wxGridCellRenderer;
class wxPanel;
class wxSizer;
class wxSizerFlags;
class wxSpinCtrl;
class wxStaticText;
class wxTextCtrl;
class wxWindow;
namespace obs {
class EventVar;
}

void ocpnios_FloatPluginPanes(wxAuiManager* mgr);

/** A grid cell renderer that draws a bool cell as an iOS switch. */
wxGridCellRenderer* ocpnios_NewSwitchCellRenderer();
/**
 * Adds buttons to find sources and to open the Data Monitor to vbox of the
 * connections panel; finding a source notifies evt_add_connection.
 */
void ocpnios_AddSourceButtons(wxWindow* panel, wxSizer* vbox,
                              obs::EventVar& evt_add_connection);
/** Lays out the connection editor with a Cancel and Done bar. */
void ocpnios_ConnEditLayout(wxWindow* edit_panel);
/**
 * Creates the NMEA filter row in row, as NmeaFilterRow does on other
 * platforms: it must create checkbox and filter_period, with row as parent,
 * and set the row's sizer, the period below the checkbox. NmeaFilterRow
 * then sets their values (Cancel()).
 */
void ocpnios_NmeaFilterRowLayout(wxPanel* row, wxCheckBox*& checkbox,
                                 wxTextCtrl*& filter_period);
/**
 * Lays out the netmask row in two rows, with the values on the right: adds
 * the labels, text and spin, which NetmaskRow has created, with flags, and
 * sets the row's sizer.
 */
void ocpnios_NetmaskRowLayout(wxPanel* row, wxStaticText* text,
                              wxSpinCtrl* spin, const wxSizerFlags& flags);

#endif  // __OCPN__IOS__

#endif  // IOS_GUI_HOOKS_H_
