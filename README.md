# fltk-utils

Utility classes and generic widgets for FLTK.

The first implemented utility is monitor-profile window placement. It depends only
on FLTK 1.4.5 and C++17. No JSON, database, docking or platform SDK is required.
Code is LGPL-2.1-or-later; author Hans Dijkema, hans@dijkewijk.nl.

## Use

```cpp
#include <fltk_utils/window_state.h>
#include <FL/Fl_Preferences.H>

Fl_Preferences prefs(Fl_Preferences::USER_L,"vendor","application");
window.size_range(600,450);
const bool maximized=fltk_utils::restore_window(window,prefs,"main");
window.show();
if(maximized) window.maximize();
// After the host accepts close, before hiding:
fltk_utils::save_window(window,prefs,"main");
```

The host owns the window/preferences and chooses when IO is allowed. All calls
require the GUI thread and a display. screen_profile(int) identifies logical
monitor/work rectangles plus FLTK scale without relying on enumeration order.
restore_window clamps position/size, respects minimum size where the work area
permits, and returns a saved maximized flag. Missing settings/displays fall back
to current defaults. save_window preserves prior normal bounds when maximized,
flushes preferences and throws on a reported write failure. No document data is
stored. The host decides Escape behavior; this utility does not intercept keys.

## Build

```sh
cmake -S . -B build/native -DFLTK_DIR=/path/to/FLTK/CMake
cmake --build build/native --config Release
ctest --test-dir build/native -C Release --output-on-failure
cmake --install build/native --prefix /path/to/sdk --config Release
```

Normal configuration never downloads dependencies. Consumers use
find_package(fltk-utils 0.1 CONFIG REQUIRED) and link fltk-utils::fltk-utils.
FLTK_UTILS_BUILD_TESTS controls isolated native contracts. tests/consumer compiles
the same fixture against installed public headers/targets. Windows/MSVC is the
qualified platform; hardware monitor replacement and non-Windows remain open.

[Architecture](docs/DEVELOPMENT.md) explains the existing-app reuse and profile
limitations. [Header design](include/fltk_utils/window_state.h.design.md) documents
ownership, results and IO boundaries.
