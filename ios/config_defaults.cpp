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
 * iOS: defaults in the config that differ from the desktop.
 */

#include <wx/wx.h>

#include "model/config_vars.h"

#include "ios_gui_hooks.h"
#include "navutil.h"

// The text and sounding size factors start at 5, once, so that a later choice
// of the user is kept. LoadS57Config() reads them from /Settings/GlobalState.
void ocpnios_ConfigTextScaleDefault(MyConfig* cfg) {
  long done = 0;
  cfg->Read("/Settings/IOSTextScaleDefaultApplied", &done, 0L);
  if (done) return;
  g_ENCSoundingScaleFactor = 5;
  g_ENCTextScaleFactor = 5;
  cfg->Write("/Settings/ENCSoundingScaleFactor", g_ENCSoundingScaleFactor);
  cfg->Write("/Settings/ENCTextScaleFactor", g_ENCTextScaleFactor);
  cfg->Write("/Settings/GlobalState/ENCSoundingScaleFactor", 5);
  cfg->Write("/Settings/GlobalState/ENCTextScaleFactor", 5);
  cfg->Write("/Settings/IOSTextScaleDefaultApplied", 1L);
  cfg->Flush();
}
