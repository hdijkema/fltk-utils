# size_grid.cpp design

One matrix projects logical coordinates to dimensions; native popup owns stack-lived controls. Track owner/focus/grab, capture dimensions before hide clears preview, restore all native state before final callback. Host callbacks may delete the menu only on final activation.

See component docs/MODULES.md or docs/DEVELOPMENT.md and the public API for ownership, limits and qualification.
