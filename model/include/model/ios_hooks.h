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
 * Functions of the iOS app layer that the core calls. The iOS app layer is
 * in ios/.
 */

#ifndef IOS_HOOKS_H_
#define IOS_HOOKS_H_

#ifdef __OCPN__IOS__

class ArrayOfCDI;
class wxConfigBase;
class wxString;

void ocpnios_HideBusyHud();
/**
 * Maps a path into the shared data of an earlier app bundle onto the shared
 * data of the current bundle, if that file exists.
 */
void ocpnios_MapBundleDataPath(wxString& val);
/**
 * Maps a chart directory (with its "^" suffix) that no longer exists, in an
 * earlier data container of the app, onto the current container, if the
 * directory exists there, and counts it in nAdjustChartDirs. The earlier
 * container is the one saved in config by the previous run; without a saved
 * one, any container. Saves the current container in config.
 * @return false if the directory is in dirs already and must be dropped; it
 * is counted in nAdjustChartDirs then.
 */
bool ocpnios_MapContainerChartDir(wxConfigBase& config, const ArrayOfCDI& dirs,
                                  wxString& dirname, int& nAdjustChartDirs);
void ocpnios_ShowBusyHud();
void ocpnios_ShowStartupBusy();
void ocpnios_WaitUntilActive();

#endif  // __OCPN__IOS__

#endif  // IOS_HOOKS_H_
