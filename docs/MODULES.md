# Modules

- [window_state.h](../include/fltk_utils/window_state.h.design.md): small public placement API.
- [window_state.cpp](../src/window_state.cpp.design.md): monitor profiles, clamping and IO.
- [CMake](../CMakeLists.txt.design.md): standalone/installed FLTK-only package.
- [native contracts](../tests/window_state.cpp.design.md): isolated preferences and maximize.
- [installed consumer](../tests/consumer/CMakeLists.txt.design.md): exported-header qualification.

## Modeless transient content
[modeless_popup.h](../include/fltk_utils/modeless_popup.h.design.md) exports the owner-bound generic content window. [Implementation](../src/modeless_popup.cpp.design.md) handles scoped event routing, work-area clamping and owner liveness, without app commands/data. [Native contracts](../tests/modeless_popup.cpp.design.md) exercise outside forwarding, Escape, ordinary callbacks and owner closure.
