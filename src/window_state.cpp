// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/window_state.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Preferences.H>
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace fltk_utils {
// Geometry-based keys deliberately avoid platform hardware IDs and JSON/OS SDKs.
std::string screen_profile(int screen) {
    if(screen<0 || screen>=Fl::screen_count()) throw std::invalid_argument("Invalid display");
    int x,y,w,h,wx,wy,ww,wh;
    Fl::screen_xywh(x,y,w,h,screen); Fl::screen_work_area(wx,wy,ww,wh,screen);
    std::string key="screen";
    for(int value : {x,y,w,h,wx,wy,ww,wh,static_cast<int>(std::lround(Fl::screen_scale(screen)*100))}) key+="_"+std::to_string(value);
    return key;
}
// Adapted from Hans's existing Anathrion/Penthario FLTK placement policies.
// Settings are plain preferences, separate from documents and recovery stores.
bool restore_window(Fl_Window& window,Fl_Preferences& preferences,const char* id) {
    Fl_Preferences state(preferences,id);
    char last[256]; state.get("last_screen",last,"",sizeof(last));
    int screen=window.screen_num();
    for(int i=0;i<Fl::screen_count();++i) if(screen_profile(i)==last) { screen=i; break; }
    Fl_Preferences profile(state,screen_profile(screen).c_str());
    int x,y,w,h,maximized;
    profile.get("x",x,window.x()); profile.get("y",y,window.y());
    profile.get("width",w,window.w()); profile.get("height",h,window.h()); profile.get("maximized",maximized,0);
    int minimum_w=160,minimum_h=100; window.get_size_range(&minimum_w,&minimum_h);
    int sx,sy,sw,sh; Fl::screen_work_area(sx,sy,sw,sh,screen);
    w=std::clamp(w,std::min(std::max(160,minimum_w),sw),sw);
    h=std::clamp(h,std::min(std::max(100,minimum_h),std::max(1,sh-40)),std::max(1,sh-40));
    x=std::clamp(x,sx,sx+std::max(0,sw-w)); y=std::clamp(y,sy+30,sy+std::max(30,sh-h));
    window.resize(x,y,w,h); return maximized==1;
}
// Store a normal rectangle separately from maximize state; only the host's
// accepted-close path decides whether these UI preferences should be written.
void save_window(const Fl_Window& window,Fl_Preferences& preferences,const char* id) {
    Fl_Preferences state(preferences,id);
    const int screen=Fl::screen_num(window.x(),window.y(),window.w(),window.h());
    const auto key=screen_profile(screen); state.set("last_screen",key.c_str());
    Fl_Preferences profile(state,key.c_str());
    const bool maximized=window.maximize_active()!=0; profile.set("maximized",maximized ? 1 : 0);
    if(!maximized) { profile.set("x",window.x()); profile.set("y",window.y()); profile.set("width",window.w()); profile.set("height",window.h()); }
    if(preferences.flush()<0) throw std::runtime_error("Cannot save window placement");
}
}
