# Window placement architecture

The host supplies a native window and preference namespace. restore_window reads
the saved last monitor profile, matches current geometry/DPI, reads that profile's
normal rectangle and clamps it to the work area/minimum size. It returns the
maximized flag so the host can maximize after showing. save_window finds the
current monitor, stores its profile/flag and updates normal bounds only when not
maximized, then flushes. A failed reported flush throws to the accepted-close path.

This extracts the FLTK screen/clamping policies already used by Anathrion and
Penthario. It intentionally takes Fl_Preferences rather than their app state/JSON
types. Other applications are not migrated as a side effect. Typelior owns access
to its normal preferences, Escape handling and document recovery independently.

Screen geometry/work area/scale form a readable profile key. Index reordering
does not affect it; moving/changing a monitor or DPI deliberately selects another
profile. Missing profiles use defaults and visibility clamping. This is not a
persistent hardware identity or a tested multi-monitor hotplug service. Only the
main client rectangle/maximization is currently integrated; dock workspace state
and dialog placement are separate future policies.

Tests use explicit build-local preference roots, reopen saved data, exercise native
maximize while retaining normal dimensions, and reject offscreen/extreme geometry
by clamping. The installed consumer uses those same public calls. No test reads
normal app/user document data. See [decision](adr/001-window-placement.md).

## Optional native numbers

The domain-free OptionalNumber reuses Fl_Spinner controls/drawing/resize/keyboard
routing and changes only numeric meaning/callbacks. Presentation number_/rendered_
metadata preserves exact setters until an edit, without owning any document.
Invalid text remains available for host validation. Source/installed tests exercise
actual embedded callbacks and precision; Typelior supplies dialog/theme captures.
See [header contract](../include/fltk_utils/optional_number.h.design.md).

## Size selection

SizeGrid owns only transient dimensions and primitive paint/input. SizeMenu owns
a synchronous native popup and restores grab/focus/modal construction state before
calling the host. Applications own meaning, persistence, theme and translation.
See [API/lifetime/verification](SIZE-GRID.md).

## ModelessPopup
A parent-owned set of ordinary native controls lives in an application-owned popup window. popup(owner,x,y) returns immediately; no modal state or grab is created. A pre-dispatch hook dismisses outside presses while forwarding the same event, preserving editor caret behavior. Nested native grabs/modal dialogs retain their own dispatch. Hide restores only its own hook; dormant chained dispatch is safe to reopen. Track the owner with Fl_Widget_Tracker and a 50 ms scoped timeout. Windows FLTK re-shows owned nonmodal windows on owner hide: the show override refuses this when its tracked owner is absent/hidden, preventing orphan resurrection. Host model/range validation remains separate.
