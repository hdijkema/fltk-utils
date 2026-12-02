# tests/window_state.cpp design

Test-owned explicit preference root is saved, destroyed and reopened before checking the normal rectangle. A synthetic native window maximizes and saves without overwriting normal width, then hides. Extreme/offscreen/corrupt dimensions are clamped to the current work area. No ordinary application state, patient data or clipboard is accessed.
