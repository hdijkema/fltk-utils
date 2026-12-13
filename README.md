# fltk-utils

Utility classes and generic widgets for FLTK.

The first implemented utility is monitor-profile window placement. It depends only
on FLTK 1.4.5 and C++17. No JSON, database, docking or platform SDK is required.
Code is LGPL-2.0-only WITH FLTK-exception; author Hans Dijkema, hans@dijkewijk.nl.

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

## Optional numeric spinner (0.1.1)

OptionalNumber extends native Fl_Spinner; empty is distinct from zero, dot/comma
edits remain validated and repeat buttons clamp. Silent setters preserve exact
unedited values beyond display precision. Host code owns units/error/inheritance
semantics. No custom painting, engine or persistence dependency is added.

```cpp
#include <fltk_utils/optional_number.h>
auto* amount = new fltk_utils::OptionalNumber(20,20,110,28,"Points");
amount->range(0,200); amount->step(.5);
amount->value(std::nullopt); // Keep/inherit is host policy.
// After editing: amount->value() returns an optional or throws for invalid text.
```

See [API contract](include/fltk_utils/optional_number.h.design.md) and
[implementation](src/optional_number.cpp.design.md).

## Project license

Original project code is licensed under **LGPL-2.0-only WITH FLTK-exception**, matching
FLTK's LGPL version 2 plus its exception. See [LICENSE](LICENSE) for the full
grant and [licensing scope](docs/LICENSING.md) for third-party boundaries.

fltk-utils is based in part on the work of the
[FLTK project](https://www.fltk.org/).

## Rectangular size picker (0.2.0)

[SizeGrid/SizeMenu API and lifetime contracts](docs/SIZE-GRID.md) document the
shared picker used by Typelior. Native FLTK menu chrome, keyboard/pointer choices,
modal restoration and host theme/translation hooks require no additional library.

## Modeless content window (0.3)
Use `<fltk_utils/modeless_popup.h>` and target `fltk-utils::fltk-utils`. Construct ModelessPopup(width,height), add ordinary heap FLTK children, end(), then popup(shown_owner,root_x,root_y). The application owns the popup; FLTK owns its children. Hide is safe during an action callback; destroy it only after nested menus return. It dismisses on outside press/Escape/owner closure and returns immediately without a nested loop. No application/document dependency is introduced. See docs/MODULES.md for API and native contracts.
