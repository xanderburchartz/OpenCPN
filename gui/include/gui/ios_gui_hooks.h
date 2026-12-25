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

class wxAuiManager;
class wxDC;
class wxString;
class wxWindow;

void ocpnios_FloatPluginPanes(wxAuiManager* mgr);

/**
 * Shows the welcome message as an iOS alert with Agree and Cancel.
 * @return true when the user agrees.
 */
bool ocpnios_ShowNavWarning(const wxString& title, const wxString& message);

/**
 * Draws the message ws of a data monitor entry on the two text lines below
 * its source line at y, shortened to the width of win. line_height is the
 * height of one entry: three text lines.
 */
void ocpnios_DrawTtyMessage(wxWindow* win, wxDC& dc, const wxString& ws, int y,
                            int line_height);

#endif  // __OCPN__IOS__

#endif  // IOS_GUI_HOOKS_H_
