# CMakeLists.txt design

Build/export C++17 static fltk-utils::fltk-utils against installed or already supplied FLTK 1.4.5; never fetch. Optional native tests use an explicit build-local preference root. Versioned config, includes, library and retained LGPL license install independently of any app.

## Paragraph/architecture increment (2026-12-02)

Add OptionalNumber and its source/installed contract target in SDK 0.1.1. Dependencies remain FLTK/C++17 only; normal builds never download.

## Table flow and insertion increment (2026-12-05)

0.2.0 exports SizeGrid/SizeMenu and adds isolated four-scale native contracts. Images are a test-only dependency.

fltk-utils 0.3 exports ModelessPopup and adds its native contract. The utility remains C++17 and depends only on FLTK; it has no engine, document, ribbon or application dependency. The installed consumer repeats the native modeless fixture.
