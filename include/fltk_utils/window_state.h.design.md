# include/fltk_utils/window_state.h design

All functions require the GUI thread and a display. Host owns the window/preferences. screen_profile returns logical monitor/work/DPI identity; restore_window returns whether to maximize after show and clamps dimensions/position. save_window flushes accepted UI state and throws on a reported write failure; maximized bounds do not replace saved normal bounds.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
