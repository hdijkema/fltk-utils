// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <string>
class Fl_Window;
class Fl_Preferences;
namespace fltk_utils {
// Current logical monitor/work rectangle and process DPI form a stable profile
// key, independent of screen enumeration order. GUI thread; requires a display.
std::string screen_profile(int screen);
// Restore client position/size for the last available screen profile. Clamp to
// its work area and native size minimum. Return whether to maximize after show().
// Caller owns preferences and IO namespace; missing/corrupt fields use defaults.
bool restore_window(Fl_Window&,Fl_Preferences&,const char* id);
// Record one screen-specific normal rectangle and maximized state. Maximizing
// never overwrites the saved normal rectangle. Flush failure throws; GUI thread.
void save_window(const Fl_Window&,Fl_Preferences&,const char* id);
}
