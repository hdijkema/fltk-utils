# ModelessPopup public contract
An FLTK-only owner-bound borderless content window. Parent-owned ordinary children supply host-specific content; this class does not know documents, fonts or commands. popup(owner,root_x,root_y) requires a shown owner, clamps to its screen work area and returns immediately. There is no modal flag, grab or private event loop. GUI thread only. One modeless popup is visible per library instance. Escape closes it; an outside press closes it and continues to the original target. Native nested grabs/modal dialogs retain their own input. Owner closure/deletion and destruction dismiss it. The host must not destroy/reparent popup contents in a nested menu loop; hiding is safe.

The native tests use owned windows/local event payloads and verify dispatch chaining/restoration, action callbacks, Escape, outside forwarding and owner closure. Other OS window managers require their own qualification.

Opening preserves the preceding tracked editor focus until the user explicitly focuses a popup child. The guarded show override prevents Windows FLTK from resurrecting an owned nonmodal popup after its owner closes.
