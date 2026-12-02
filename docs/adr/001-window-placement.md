# ADR-001: Independent FLTK window placement

Date: 2026-12-02. Status: implemented in 0.1.0.

Make or Reuse Open Source: adapt Hans's existing Anathrion/Penthario screen and
clamping policies into a small FLTK-only utility. Reuse Fl_Preferences instead
of introducing JSON/app state, an OS monitor SDK or a settings framework. This
belongs in fltk-utils rather than docking, since any top-level window can use it.

The host owns access timing, preference namespaces, close checks and Escape policy.
Keep normal dimensions separate from maximization and key per-monitor profiles by
logical screen/work geometry and scale. Restore clamps invalid/missing geometry;
reported write failures throw. Document storage is unaffected. Existing apps are
not automatically migrated. Hardware identities/hotplug and non-Windows remain
future qualification, not implied by the geometry-keyed profile.
