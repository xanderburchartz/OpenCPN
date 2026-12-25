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
 * iOS: chart directories in an earlier data container of the app.
 */

#include <wx/filefn.h>
#include <wx/filename.h>
#include <wx/string.h>
#include <wx/utils.h>

#include "ios_gui_hooks.h"

// The app's data container is <parent>/<UUID>, and the UUID changes when the
// app is installed again; the old container is then gone. A chart directory
// that no longer exists, under <parent>/<old UUID>/Documents of a container
// that no longer exists, moves to the same place in the current container
// when that directory exists. Other paths, such as the Documents of another
// app, are left as they are.

// /var is a link to /private/var: compare paths in either form.
static wxString NoPrivate(const wxString& path) {
  wxString rest;
  return path.StartsWith("/private/", &rest) ? "/" + rest : path;
}

bool ocpnios_MapContainerChartDir(wxString& dirname) {
  const wxString path = dirname.BeforeFirst('^');
  if (wxDirExists(path)) return false;

  const wxString home = wxGetHomeDir();
  const wxString docs = "/Documents";
  const int at = path.Find(docs);
  if (at <= 0) return false;
  const wxString rest = path.Mid(at);
  if (rest.length() > docs.length() && rest[docs.length()] != '/') return false;

  // Only a container next to the current one.
  if (wxDirExists(path.Left(at))) return false;
  wxFileName old_container = wxFileName::DirName(path.Left(at));
  wxFileName container = wxFileName::DirName(home);
  if (old_container.GetDirCount() < 2 || container.GetDirCount() < 2)
    return false;
  old_container.RemoveLastDir();
  container.RemoveLastDir();
  if (NoPrivate(old_container.GetPath()) != NoPrivate(container.GetPath()))
    return false;

  const wxString new_path = home + rest;
  if (!wxDirExists(new_path)) return false;

  const wxString magic = dirname.AfterFirst('^');
  dirname = magic.IsEmpty() ? new_path : new_path + "^" + magic;
  return true;
}
