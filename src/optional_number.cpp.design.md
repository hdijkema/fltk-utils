# Optional spinner execution

The constructor reuses Fl_Spinner's child widgets/drawing and replaces only their
callbacks/numeric meaning. The input permits blank/dot/comma text and notifies the
ordinary host callback as it changes. value parses invariant finite doubles with
whitespace/plus support and validates bounds. Invalid edits remain visible.

A silent setter formats through the classic locale and keeps number_/rendered_
as presentation metadata, preserving unedited precision. A real input callback
invalidates that shortcut even if the user retypes the displayed value. step restores
raw text after the base mutator changes its input type/content. changed reads the
edited/exact value for repeat actions, clamps at bounds and notifies once; invalid
text is retained for host validation. There is no custom drawing or document model.
Source/installed tests exercise actual child callbacks and precision behavior.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
