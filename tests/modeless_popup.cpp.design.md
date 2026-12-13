# Modeless native contracts
Use two test-owned native windows and a local FLTK event dispatcher. Verify shown/nonmodal/nongrab state, normal command activation without a private loop, inside-event forwarding, outside dismissal with delivery to its target, Escape restoration and owner-close cleanup. Restore the original dispatcher before exit. No OS mouse, keyboard, clipboard or user preferences are used.

A real owned input keeps keyboard focus across popup opening; owner closure is checked within a bounded owner-thread event loop. This also covers Windows FLTK hide/re-show behavior.
