// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <FL/Fl_Widget.H>
#include <FL/Fl_Menu_Button.H>
#include <functional>
#include <string>
#include <utility>
class Fl_Window;
namespace fltk_utils {
struct GridSize { int columns=0,rows=0; };
// Rectangular size choice; the FLTK parent owns the widget, no document is stored.
// GUI thread; dimensions 1..16. Browsing calls preview, activation alone calls
// the native widget callback. Silent value setters reject outside dimensions.
class SizeGrid : public Fl_Widget {
public:
    SizeGrid(int x,int y,int width,int height,int columns=10,int rows=8);
    GridSize value() const { return value_; }
    void value(GridSize size);
    void preview(std::function<void(GridSize)> callback) { preview_=std::move(callback); }
    int handle(int event) override;
protected:
    void draw() override;
private:
    int columns_,rows_;
    GridSize value_;
    bool pressed_=false;
    std::function<void(GridSize)> preview_;
    void point();
    void update(GridSize size);
};
// Native menu-arrow control with a bounded 10x8 size popup and a further action.
// Host supplies copied captions, formatting and optional popup theme setup; no CSS
// dependency. Callback fires once after grab/focus/modal restoration, never on
// hover/Cancel. more() distinguishes the further action from a committed size.
// Keep callbacks/owner alive through open(); destruction in the final callback is
// allowed. All operations run on the GUI thread; no nested open on the same menu.
class SizeMenu : public Fl_Menu_Button {
public:
    SizeMenu(int x,int y,int width,int height,const char* label=nullptr);
    GridSize selected_size() const { return size_; }
    bool more() const { return more_; }
    void more_caption(std::string text) { more_caption_=std::move(text); }
    void format(std::function<std::string(GridSize)> callback) { format_=std::move(callback); }
    void theme(std::function<void(Fl_Window&)> callback) { theme_=std::move(callback); }
    void open();
    int handle(int event) override;
private:
    GridSize size_;
    bool more_=false,opening_=false;
    std::string more_caption_="More...";
    std::function<std::string(GridSize)> format_;
    std::function<void(Fl_Window&)> theme_;
};
}
