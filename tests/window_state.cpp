// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/window_state.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Preferences.H>
#include <filesystem>
#include <iostream>
#include <stdexcept>
void require(bool value,const char* message) { if(!value) throw std::runtime_error(message); }
// Test-owned preference root only. No global user settings or document IO.
int main(int argc,char** argv) {
    try {
        require(argc==2,"Supply explicit isolated preference directory");
        std::filesystem::create_directories(argv[1]);
        Fl_Double_Window window(640,480); window.size_range(300,200);
        int sx,sy,sw,sh; Fl::screen_work_area(sx,sy,sw,sh,0);
        window.resize(sx+20,sy+40,std::min(640,sw-40),std::min(480,sh-80));
        const int x=window.x(),y=window.y(),w=window.w(),h=window.h();
        {
            Fl_Preferences saved(argv[1],"tests","window-placement",Fl_Preferences::USER_L);
            fltk_utils::save_window(window,saved,"main");
        }
        Fl_Preferences preferences(argv[1],"tests","window-placement",Fl_Preferences::USER_L);
        window.resize(0,0,320,240); fltk_utils::restore_window(window,preferences,"main");
        require(window.x()==x && window.y()==y && window.w()==w && window.h()==h,"Normal rectangle did not roundtrip");
        Fl_Preferences state(preferences,"main"),profile(state,fltk_utils::screen_profile(0).c_str());
        window.show(); Fl::check(); window.maximize(); Fl::check();
        require(window.maximize_active()!=0,"Native maximize fixture did not maximize");
        fltk_utils::save_window(window,preferences,"main");
        int normal_width=0; profile.get("width",normal_width,0);
        require(normal_width==w,"Maximize overwrote the normal rectangle");
        window.un_maximize(); Fl::check(); window.hide();
        profile.set("x",-2000000000); profile.set("y",2000000000); profile.set("width",-1); profile.set("height",2000000000); profile.set("maximized",1);
        require(fltk_utils::restore_window(window,preferences,"main"),"Maximized flag was lost");
        require(window.x()>=sx && window.y()>=sy && window.x()+window.w()<=sx+sw && window.y()+window.h()<=sy+sh,"Invalid rectangle escaped work area");
        std::cout<<"PASS isolated per-screen placement and invalid-rectangle clamping\n";
    } catch(const std::exception& error) { std::cerr<<error.what()<<'\n'; return 1; }
}
