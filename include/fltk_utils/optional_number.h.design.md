# Optional native numeric control API

OptionalNumber extends Fl_Spinner and retains its parent-owned input/repeat buttons,
native arrows, keyboard routing and resize behavior. Use it on the GUI thread;
FLTK owns it through its parent. value() returns nullopt only for blank input and
throws invalid_argument for invalid/nonfinite/out-of-bounds text. value(optional)
is silent and retains the exact programmatic number until an actual edit, even
when its display is rounded. Explicit zero is never absence.

step requires a finite positive increment; repeat actions clamp rather than wrap.
precision accepts 0..9 decimals. input() borrows the embedded input for editing;
do not replace its callback. Use this numeric API rather than base value/type/format
mutators, which do not express optional semantics. Host code chooses units,
inheritance/mixed meaning, bounds and error UI. No document/persistence dependency.
See [implementation](../../src/optional_number.cpp.design.md).

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
