# SizeGrid and SizeMenu, fltk-utils 0.2

Headers: `<fltk_utils/size_grid.h>`. Target: `fltk-utils::fltk-utils`.
C++17 and FLTK 1.4.5 only; no CSS, document engine, SVG or persistence dependency.
All methods/callbacks require the GUI thread. FLTK parent owns heap widgets.

SizeGrid renders one matrix with 1..16 rows/columns, so hover/resize does not move
or reparent child widgets. `{0,0}` means no preview. `value()` setters are silent,
validate bounds and leave previous state on invalid input. `preview(callback)`
receives pointer/keyboard dimension changes; it must not delete the control.
The ordinary widget callback means activation only. Arrow keys change counts,
Home/End choose first/last sizes, Enter/Space activate. Pointer dragging highlights
the whole rectangle; release inside commits. Leave clears a pointer preview.

```cpp
auto* menu = new fltk_utils::SizeMenu(x, y, w, h);
menu->more_caption("Exact dimensions...");
menu->format([](fltk_utils::GridSize s) {
    return std::to_string(s.columns) + " x " + std::to_string(s.rows);
});
menu->callback(host_choice, host_context);
```

SizeMenu preserves native Fl_Menu_Button arrow painting, while click/Space/Enter/
Alt+Down opens a bounded 10x8 SizeGrid and further-action button. `format` supplies
copied display text, `more_caption` supplies copied action text, `theme` can style
the borrowed popup and its standard controls before show. Formatting/theme must
keep controls alive. The synchronous popup blocks on the GUI event loop.
Cancel/Escape/outside dismissal calls no host callback and retains the previous
committed result. Activation restores previous grab, focus and modal parent first;
then one callback reads `more()` or `selected_size()`. The final callback may delete
the menu. Owners must not reparent the menu or replace its callbacks mid-popup.
Recursive open is ignored. Disabled/hidden/no-window menus do not open. Very small
work areas below 100x120 are refused. Popup and construction context restore on
exception; no document action is performed by the component.

Native regression tests use own windows and event fields, with light/dark captures,
100/125/150/200% FLTK screen scales, pointer/keyboard choices, further action,
Escape/outside, disabled controls and parent modal/focus/grab restoration. Installed
consumers link the same fixture against exports. This is not OS event injection,
full screen-reader accessibility or hardware monitor replacement qualification.
