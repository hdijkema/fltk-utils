// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/size_grid.h>
#include <FL/Fl.H>
#include <FL/Fl_Menu_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <stdexcept>
namespace fltk_utils {
SizeGrid::SizeGrid(int x,int y,int width,int height,int columns,int rows)
    : Fl_Widget(x,y,width,height),columns_(columns),rows_(rows) {
    if(columns<1 || rows<1 || columns>16 || rows>16) throw std::invalid_argument("Size grid needs 1..16 rows and columns");
    color(FL_BACKGROUND2_COLOR); labelcolor(FL_FOREGROUND_COLOR); selection_color(FL_SELECTION_COLOR);
}
// {0,0} is the explicit absence of a preview, not a zero-size selection.
void SizeGrid::value(GridSize size) {
    if(size.columns<0 || size.rows<0 || size.columns>columns_ || size.rows>rows_ || (!size.columns != !size.rows))
        throw std::invalid_argument("Size outside visible grid");
    value_=size; redraw();
}
void SizeGrid::update(GridSize size) {
    if(size.columns==value_.columns && size.rows==value_.rows) return;
    value(size); if(preview_) preview_(size);
}
// The same logical cell projection works after native resize and DPI scaling.
void SizeGrid::point() {
    if(!Fl::event_inside(this)) { update({}); return; }
    update({std::clamp((Fl::event_x()-x())*columns_/std::max(1,w())+1,1,columns_),
            std::clamp((Fl::event_y()-y())*rows_/std::max(1,h())+1,1,rows_)});
}
int SizeGrid::handle(int event) {
    if(event==FL_HIDE || event==FL_DEACTIVATE) { pressed_=false; value({}); return 1; }
    if(!active_r()) return 0;
    if(event==FL_ENTER || event==FL_MOVE || event==FL_DRAG) { point(); if(window()) window()->cursor(FL_CURSOR_DEFAULT); return 1; }
    if(event==FL_LEAVE) { if(!pressed_) update({}); return 1; }
    if(event==FL_FOCUS) { if(!value_.columns) update({1,1}); redraw(); return 1; }
    if(event==FL_UNFOCUS) { redraw(); return 1; }
    if(event==FL_PUSH && Fl::event_button()==FL_LEFT_MOUSE) { take_focus(); pressed_=true; point(); return 1; }
    if(event==FL_RELEASE && pressed_) { pressed_=false; point(); if(value_.columns) do_callback(); return 1; }
    if(event==FL_KEYDOWN) {
        const auto key=Fl::event_key(); auto size=value_.columns ? value_ : GridSize{1,1};
        if(key==FL_Left || key==FL_Right || key==FL_Up || key==FL_Down || key==FL_Home || key==FL_End) {
            if(key==FL_Left) --size.columns; if(key==FL_Right) ++size.columns;
            if(key==FL_Up) --size.rows; if(key==FL_Down) ++size.rows;
            if(key==FL_Home) size={1,1}; if(key==FL_End) size={columns_,rows_};
            size.columns=std::clamp(size.columns,1,columns_); size.rows=std::clamp(size.rows,1,rows_); update(size); return 1;
        }
        if(key==FL_Enter || key==FL_KP_Enter || key==' ') { update(size); do_callback(); return 1; }
    }
    return Fl_Widget::handle(event);
}
// Paint one matrix, rather than a child widget for every cell. FLTK handles scale.
void SizeGrid::draw() {
    fl_push_clip(x(),y(),w(),h()); fl_color(color()); fl_rectf(x(),y(),w(),h());
    for(int row=0;row<rows_;++row) for(int column=0;column<columns_;++column) {
        const int left=x()+column*w()/columns_+1,top=y()+row*h()/rows_+1;
        const int width=(column+1)*w()/columns_-column*w()/columns_-3,height=(row+1)*h()/rows_-row*h()/rows_-3;
        const bool selected=column<value_.columns && row<value_.rows && active_r();
        if(selected) { fl_color(fl_color_average(selection_color(),color(),.22f)); fl_rectf(left,top,width,height); }
        fl_color(active_r() ? (selected ? selection_color() : fl_color_average(labelcolor(),color(),.45f)) : fl_inactive(labelcolor())); fl_rect(left,top,width,height);
    }
    if(Fl::focus()==this) draw_focus(FL_BORDER_BOX,x(),y(),w(),h()); fl_pop_clip();
}
namespace {
// Match native palette modal ownership and outside-click/Escape cancellation.
class SizePopup : public Fl_Menu_Window {
public:
    int action=0;
    GridSize size;
    SizePopup(int x,int y,int w,int h) : Fl_Menu_Window(x,y,w,h) { set_modal(); clear_border(); box(FL_BORDER_BOX); }
    int handle(int event) override {
        if((event==FL_KEYDOWN && Fl::event_key()==FL_Escape) || (event==FL_PUSH &&
            (Fl::event_x_root()<x_root() || Fl::event_x_root()>=x_root()+w() || Fl::event_y_root()<y_root() || Fl::event_y_root()>=y_root()+h()))) { hide(); return 1; }
        return Fl_Menu_Window::handle(event);
    }
};
struct GroupRestore {
    Fl_Group* saved=Fl_Group::current();
    bool active=true;
    void restore() { if(active) { Fl_Group::current(saved); active=false; } }
    ~GroupRestore() { restore(); }
};
}
SizeMenu::SizeMenu(int x,int y,int width,int height,const char* label) : Fl_Menu_Button(x,y,width,height,label) {}
// Only a committed size escapes the popup. Restore native state before invoking
// the host, which may open a numeric dialog or delete this menu in its callback.
void SizeMenu::open() {
    if(opening_ || !window() || !visible_r() || !active_r()) return;
    Fl_Widget_Tracker alive(this),old_focus(Fl::focus()),old_grab(Fl::grab()); GroupRestore construction;
    const int ax=window()->x_root()+x(),ay=window()->y_root()+y(); int sx,sy,sw,sh;
    Fl::screen_work_area(sx,sy,sw,sh,Fl::screen_num(ax,ay));
    if(sw<100 || sh<120) return;
    const int width=std::min(252,sw),height=std::min(264,sh);
    SizePopup panel(std::clamp(ax,sx,std::max(sx,sx+sw-width)),std::clamp(ay+h(),sy,std::max(sy,sy+sh-height)),width,height);
    auto* caption=new Fl_Box(10,6,width-20,24); caption->align(FL_ALIGN_LEFT|FL_ALIGN_INSIDE);
    auto* grid=new SizeGrid(10,36,width-20,height-88);
    grid->preview([&,caption](GridSize size) { caption->copy_label((format_ ? format_(size) : std::to_string(size.columns)+" x "+std::to_string(size.rows)).c_str()); });
    grid->callback([](Fl_Widget* widget,void* p) { auto& popup=*static_cast<SizePopup*>(p); popup.size=static_cast<SizeGrid*>(widget)->value(); popup.action=1; popup.hide(); },&panel);
    auto* more=new Fl_Button(10,height-38,width-20,28); more->copy_label(more_caption_.c_str());
    more->callback([](Fl_Widget*,void* p) { auto& popup=*static_cast<SizePopup*>(p); popup.action=2; popup.hide(); },&panel);
    panel.callback([](Fl_Widget* widget,void*) { widget->hide(); }); panel.end(); construction.restore();
    if(theme_) theme_(panel);
    auto restore=[&] {
        if(!Fl::grab() || Fl::grab()==&panel) Fl::grab(old_grab.deleted() ? nullptr : static_cast<Fl_Window*>(old_grab.widget()));
        panel.hide();
        if(!old_focus.deleted() && old_focus.widget()->visible_r()) old_focus.widget()->take_focus();
        if(!alive.deleted()) opening_=false;
    };
    opening_=true;
    try { panel.show(); grid->take_focus(); Fl::grab(&panel);
        while(!alive.deleted() && visible_r() && active_r() && panel.shown()) Fl::wait(.05);
    } catch(...) { restore(); throw; }
    const auto chosen=panel.size; const int action=panel.action; restore();
    if(alive.deleted() || !visible_r() || !active_r() || !action) return;
    more_=action==2; size_=more_ ? GridSize{} : chosen; set_changed(); do_callback();
}
int SizeMenu::handle(int event) {
    if(!active_r()) return 0;
    if(event==FL_PUSH && Fl::event_button()==FL_LEFT_MOUSE) { open(); return 1; }
    if(event==FL_KEYDOWN && (Fl::event_key()==FL_Enter || Fl::event_key()==' ' || (Fl::event_key()==FL_Down && Fl::event_state(FL_ALT)))) { open(); return 1; }
    if(event==FL_ENTER || event==FL_LEAVE || event==FL_FOCUS || event==FL_UNFOCUS) { redraw(); return 1; }
    return Fl_Menu_Button::handle(event);
}
}
