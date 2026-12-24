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
class wxScrolledWindow;
class wxWindow;

void ocpnios_FloatPluginPanes(wxAuiManager* mgr);

/**
 * Lays out the Route & Mark Manager for a phone; winr, wint, winw and winl
 * are its button panels.
 */
void ocpnios_RmdFitButtons(wxWindow* dlg, int margin, wxScrolledWindow* winr,
                           wxScrolledWindow* wint, wxScrolledWindow* winw,
                           wxScrolledWindow* winl);

#endif  // __OCPN__IOS__

#endif  // IOS_GUI_HOOKS_H_
