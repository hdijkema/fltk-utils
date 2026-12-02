# cmake/fltk-utils-config.cmake.in design

Discover FLTK core through find_dependency and import the exported static target; no app/dock/JSON/database dependency leaks into installed discovery.
