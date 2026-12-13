// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <FL/Fl_Double_Window.H>
#include <FL/Fl.H>
#include <memory>
namespace fltk_utils {
// Reusable owner-bound, borderless modeless content window. Ordinary FLTK
// children remain parent-owned. GUI thread only; no grab or nested event loop.
// One popup is visible at a time. Escape/outside press dismiss it; the outside
// press still reaches its target. Native nested menus/modal dialogs keep input.
class ModelessPopup : public Fl_Double_Window {
public:
    ModelessPopup(int width,int height);
    ~ModelessPopup() override;
    // Root logical coordinates, clamped to the owner's screen work area.
    // The owner must be shown. Returns immediately without changing selection.
    void popup(Fl_Window& owner,int root_x,int root_y);
    void show() override; // Only while the tracked owner is shown; use popup().
    void hide() override;
    int handle(int event) override;
private:
    std::unique_ptr<Fl_Widget_Tracker> owner_;
    static int dispatch(int event,Fl_Window* target);
    static void check(void*);
};
}
