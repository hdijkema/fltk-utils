# src/window_state.cpp design

screen_profile encodes native logical rectangles and rounded scale with no hardware API. restore_window selects the last available profile, gets fields with defaults, clamps to work/minimum bounds and resizes before show. save_window uses rectangle-based screen lookup compatible with a const window, stores flags/normal bounds, and treats negative Fl_Preferences::flush as failure (zero is success, one unchanged). App/document policy remains outside this module.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
