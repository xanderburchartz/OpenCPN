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
 * Functions of the iOS app layer that the core calls. They are implemented
 * in the iOS app (app/ios in the opencpn-ios repository).
 */

#ifndef IOS_HOOKS_H_
#define IOS_HOOKS_H_

#ifdef __OCPN__IOS__

#include <wx/string.h>

#include <vector>

class AisTargetData;
class ChartCanvas;
class LLRegion;
struct DateTimeFormatOptions;
class MyConfig;
class ViewPort;
class ocpnDC;
class Route;
class wxAuiManager;
class wxCheckBox;
class wxColour;
class wxDateTime;
class wxDC;
class wxDialog;
class wxFrame;
class wxGridCellRenderer;
class wxImage;
class wxPanel;
class wxRect;
class wxScrolledWindow;
class wxSizer;
class wxSizerFlags;
class wxSpinCtrl;
class wxStaticText;
class wxTextCtrl;
class wxWindow;
namespace obs {
class EventVar;
}

void ocpnios_AddAlertButtons(wxDialog* dlg, wxSizer* topsizer, long style);
void ocpnios_AddAlertTitle(wxDialog* dlg, wxSizer* topsizer,
                           const wxString& caption);
void ocpnios_AddSourceButtons(wxWindow* panel, wxSizer* vbox,
                              obs::EventVar& evt_add_connection);
void ocpnios_ApplySchemeColors(wxFrame* frame);
void ocpnios_ChartBarInfo(ChartCanvas* cc, int key,
                          const std::vector<int>& db_indexes, int scale);
void ocpnios_ChartBarKeyText(ocpnDC& dc, const wxRect& key, int y, int family,
                             int type, int scale, bool active,
                             bool eclipsed);
/** Whether there is text on the clipboard, without reading it: iOS asks the user
 * before an app reads what another app copied. */
bool ocpnios_ClipboardHasText();
/** The text on the clipboard, read once for each thing copied. */
wxString ocpnios_ClipboardText();
void ocpnios_ConfigLocaleResetOnce(MyConfig* cfg);
void ocpnios_ConfigTextScaleDefault(MyConfig* cfg);
void ocpnios_ConnEditLayout(wxWindow* edit_panel);
wxString ocpnios_DisplayPath(const wxString& path);
/** A calendar day as the iOS region writes it (order, month and day names),
 * without a time zone conversion. \a month is 1-12; \a weekday 0 none, 1 short,
 * 2 long name of the day. */
wxString ocpnios_FormatDate(int year, int month, int day, int weekday);
void ocpnios_DrawTtyMessage(wxWindow* win, wxDC& dc, const wxString& ws,
                            int& data_pos, int y, int line_height);
void ocpnios_FloatPluginPanes(wxAuiManager* mgr);
void ocpnios_HideBusyHud();
/** The folder for the icon cache of this app version, in \a dir. Removes the
 * cached icons of earlier versions. */
wxString ocpnios_IconCacheDir(const wxString& dir);
/** A date and time in the form the iOS region uses, in the time zone of the
 * options (or the user setting). An empty string: use the core's own format. */
wxString ocpnios_LocalizedDateTime(const DateTimeFormatOptions& options,
                                   const wxDateTime& date_time);
/** The colour of a mark's name: at night a dark colour becomes the dim red of
 * the night icons (ocpnios_NightIcon), else `colour` as it is. */
wxColour ocpnios_MarkNameColour(const wxColour& colour);
void ocpnios_MapBundleDataPath(wxString& val);
/** Changes a path in the data container the app had before its last update to
 * the current container. Returns false if \a path is not in there. */
bool ocpnios_MapChartPath(wxString& path);
void ocpnios_MapContainerChartDir(wxString& dirname, int& nAdjustChartDirs);
/** MBTiles: take the area that vector charts cover in \a vp out of \a region,
 * so the MBTiles show only where there is no vector chart. */
void ocpnios_MbTilesClip(const ViewPort& vp, LLRegion& region);
void ocpnios_NetmaskRowLayout(wxPanel* row, wxStaticText* text,
                              wxSpinCtrl* spin, const wxSizerFlags& flags);
wxGridCellRenderer* ocpnios_NewSwitchCellRenderer();
void ocpnios_NmeaFilterRowLayout(wxPanel* row, wxCheckBox*& checkbox,
                                 wxTextCtrl*& filter_period);
/** A waypoint or mark icon for the night colour scheme: dimmed as
 * WayPointman::CreateDimImage, but black and dark grey parts become a dim red,
 * so that a black icon stays visible on the dark chart. */
wxImage ocpnios_NightIcon(const wxImage& image);
void ocpnios_OnStartupDone();
/** Height of the home indicator strip under the chart bar, in canvas pixels
 * (the chart itself runs under it to the screen edge). */
int ocpnios_ChartBarInsetBottom(wxWindow* canvas);
int ocpnios_ChartBarKeyHeight(int height);
int ocpnios_OverlayInsetLeft(wxWindow* canvas, int top, int bottom);
int ocpnios_OverlayInsetRight(wxWindow* canvas, int top, int bottom);
/** Paste in the chart's menu: the waypoint, route or track on the clipboard. */
void ocpnios_PasteOnChart(ChartCanvas* cc);
wxColour ocpnios_PluginCardBg();
wxColour ocpnios_PluginPageBg();
wxString ocpnios_PluginWrap(wxWindow* win, const wxString& text, int width);
void ocpnios_RmdFitButtons(wxWindow* dlg, int margin, wxScrolledWindow* winr,
                           wxScrolledWindow* wint, wxScrolledWindow* winw,
                           wxScrolledWindow* winl);
/** True for the route autopilot_route_pi follows: OpenCPN itself has no active
 * route then. ocpnios_DeactivateRoute() ends it. */
bool ocpnios_RouteIsFollowed(const Route* route);
void ocpnios_DeactivateRoute();
/** Colour of the scale bar: UBLCK, which is black in every colour scheme, is
 * changed for dusk and night; otherwise it is returned as it is. */
wxColour ocpnios_ScaleBarColour(const wxColour& colour);
void ocpnios_ShowBusyHud();
bool ocpnios_ShowNavWarning(wxWindow* parent, const wxString& message);
/** The AIS target list as an iOS card; false: OpenCPN's own list. */
bool ocpnios_ShowShipsList(ChartCanvas* cc);
void ocpnios_ShowStartupBusy();
/** \a path without the part that changes when the app is updated. Only for use
 * in the name of a cached file. */
wxString ocpnios_StablePath(const wxString& path);
wxString ocpnios_TcFull(const wxString& shown);
wxString ocpnios_TcShow(const wxString& full);
void ocpnios_TidyDocuments();
void ocpnios_WaitUntilActive();

// Built-in plugins, statically linked (app/ios/static_plugins.cpp).
extern "C" {
struct ocpnios_StaticPlugin {
  const char* file_name;
  void* (*create)(void* manager);
  void (*destroy)(void* plugin);
  const char* common_name;
};
const ocpnios_StaticPlugin* ocpnios_StaticPlugins();
const ocpnios_StaticPlugin* ocpnios_FindStaticPlugin(const char* file_name);
}

// CPA with the rate of turn, as the built-in Course Predictor draws the curved
// course lines (app/ios/cpa_turn.cpp).
/** CPA and TCPA of \a target along the curved courses; false when neither
 * ship has a curved line, and the straight calculation applies. */
bool ocpnios_CurvedCPA(AisTargetData* target);
/** The CPA alarm limit for \a target: a little more while it is in alarm on a
 * curved CPA, so that a rate of turn about the limit does not make it flash. */
double ocpnios_CPAWarnLimit(const AisTargetData* target, double limit);
/** Where the two ships are at the CPA, when it was found along the curves. */
bool ocpnios_CPAPoints(const AisTargetData* target, double* target_lat,
                       double* target_lon, double* own_lat, double* own_lon);
/** The curved line takes the place of the straight course line. */
bool ocpnios_CurveReplacesCourseLine(const AisTargetData* target);
bool ocpnios_OwnCurveReplacesCourseLine();

#endif  // __OCPN__IOS__

#endif  // IOS_HOOKS_H_
