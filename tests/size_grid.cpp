// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/size_grid.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/fl_draw.H>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
using namespace fltk_utils;
namespace {
void require(bool v,const char* m) { if(!v) throw std::runtime_error(m); }
struct Probe {
    int action=0; bool seen=false; const char* output=nullptr;
    static void choose(void* data) {
        auto& self=*static_cast<Probe*>(data); auto* popup=Fl::grab(); require(popup && Fl::modal()==popup,"Grid popup lost modal/grab ownership");
        SizeGrid* grid=nullptr; Fl_Button* more=nullptr;
        for(int i=0;i<popup->children();++i) { if(auto* g=dynamic_cast<SizeGrid*>(popup->child(i))) grid=g; if(auto* b=dynamic_cast<Fl_Button*>(popup->child(i))) more=b; }
        require(grid && more,"Size popup controls missing"); self.seen=true;
        if(self.action==0) { const auto key=Fl::e_keysym; Fl::e_keysym=FL_Escape; popup->handle(FL_KEYDOWN); Fl::e_keysym=key; return; }
        if(self.action==4) { const int x=Fl::e_x_root,y=Fl::e_y_root; Fl::e_x_root=popup->x_root()-20; Fl::e_y_root=popup->y_root()-20; popup->handle(FL_PUSH); Fl::e_x_root=x; Fl::e_y_root=y; return; }
        if(self.action==2) { more->do_callback(); return; }
        const auto key=Fl::e_keysym; const int x=Fl::e_x,y=Fl::e_y,state=Fl::e_state;
        if(self.action==1) {
            Fl::e_x=grid->x()+grid->w()/4; Fl::e_y=grid->y()+grid->h()*3/16;
            grid->handle(FL_MOVE); require(grid->value().columns==3 && grid->value().rows==2,"Hover size projection incorrect");
            if(self.output) { popup->redraw(); Fl::check(); Fl::flush(); std::unique_ptr<Fl_RGB_Image> image(fl_capture_window(popup,0,0,popup->w(),popup->h())); require(image && !fl_write_png(self.output,image.get()),"Cannot capture size popup"); }
            Fl::e_keysym=FL_Button+FL_LEFT_MOUSE; Fl::e_state=FL_BUTTON1; grid->handle(FL_PUSH); Fl::e_state=0; grid->handle(FL_RELEASE);
        } else {
            grid->value({2,3}); Fl::e_keysym=FL_Right; grid->handle(FL_KEYDOWN); Fl::e_keysym=FL_Enter; grid->handle(FL_KEYDOWN);
        }
        Fl::e_keysym=key; Fl::e_x=x; Fl::e_y=y; Fl::e_state=state;
    }
};
}
// Test-owned native windows only; display/DPI regression evidence, not OS input injection.
int main(int argc,char** argv) {
 try {
    require(argc==3,"Supply scale percent and artifacts"); const int scale=std::stoi(argv[1]); Fl::screen_scale(0,scale/100.f);
    const auto path=std::filesystem::path(argv[2]); std::filesystem::create_directories(path);
    Fl_Double_Window window(380,220,"Size picker contracts"); window.set_modal();
    auto* menu=new SizeMenu(20,30,180,28,"Size"); menu->more_caption("Exact dimensions..."); auto* focus=new Fl_Button(20,90,180,28,"Return focus");
    window.end(); window.show(); focus->take_focus(); Fl::check();
    int callbacks=0; menu->callback([](Fl_Widget*,void* p) { require(!Fl::grab(),"Host callback retained popup grab"); ++*static_cast<int*>(p); },&callbacks);
    for(bool dark:{false,true}) {
        menu->theme([dark](Fl_Window& popup) { popup.color(dark ? fl_rgb_color(32,32,32) : FL_BACKGROUND_COLOR); popup.labelcolor(dark ? FL_WHITE : FL_BLACK); for(int i=0;i<popup.children();++i) { auto* child=popup.child(i); child->color(dark ? fl_rgb_color(32,32,32) : FL_BACKGROUND2_COLOR); child->labelcolor(dark ? FL_WHITE : FL_BLACK); child->selection_color(fl_rgb_color(0,110,210)); } });
        const auto image=(path/(dark ? "dark.png" : "light.png")).string(); Probe cancel; Fl::add_timeout(.02,Probe::choose,&cancel); menu->open(); Fl::remove_timeout(Probe::choose,&cancel);
        require(cancel.seen && Fl::modal()==&window && Fl::focus()==focus,"Cancel failed to restore parent modal/focus"); const auto before=callbacks;
        Probe outside{4}; Fl::add_timeout(.02,Probe::choose,&outside); menu->open(); Fl::remove_timeout(Probe::choose,&outside); require(callbacks==before,"Outside dismissal activated a choice");
        Probe pick{1,false,image.c_str()}; Fl::add_timeout(.02,Probe::choose,&pick); menu->open(); Fl::remove_timeout(Probe::choose,&pick);
        require(callbacks==before+1 && !menu->more() && menu->selected_size().columns==3 && menu->selected_size().rows==2,"Mouse choice did not commit once");
        Probe keyboard{3}; Fl::add_timeout(.02,Probe::choose,&keyboard); menu->open(); Fl::remove_timeout(Probe::choose,&keyboard);
        require(callbacks==before+2 && menu->selected_size().columns==3 && menu->selected_size().rows==3,"Keyboard choice incorrect");
        Probe more{2}; Fl::add_timeout(.02,Probe::choose,&more); menu->open(); Fl::remove_timeout(Probe::choose,&more); require(callbacks==before+3 && menu->more(),"Further action lost distinct result");
    }
    menu->deactivate(); const auto before=callbacks; menu->open(); require(callbacks==before && !Fl::grab(),"Disabled menu opened"); window.hide();
    std::cout<<"PASS size grid mouse/keyboard, light/dark, modal/grab/focus restoration at "<<scale<<" percent\n"; return 0;
 } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
