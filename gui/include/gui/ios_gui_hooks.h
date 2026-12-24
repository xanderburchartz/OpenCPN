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
class wxWindow;

void ocpnios_FloatPluginPanes(wxAuiManager* mgr);

/**
 * Space to keep free at the left edge of canvas for the rounded screen
 * corners, for an overlay between top and bottom (canvas client
 * coordinates, logical pixels). Returns logical pixels.
 */
int ocpnios_OverlayInsetLeft(wxWindow* canvas, int top, int bottom);

#endif  // __OCPN__IOS__

#endif  // IOS_GUI_HOOKS_H_
