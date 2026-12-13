// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/modeless_popup.h>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <stdexcept>
#include <iostream>
#include <chrono>
namespace {
void require(bool ok,const char* text) {if(!ok) throw std::runtime_error(text);}
int events=0;
int chained(int event,Fl_Window* target) {if(event==FL_PUSH) {++events;return 1;}return Fl::handle_(event,target); }
}
// Test-owned native windows and local dispatch payloads; no OS input/clipboard.
int main() {
 try {
    Fl_Double_Window owner(480,320,"Modeless popup contracts");auto* editor=new Fl_Input(10,10,200,30);owner.end();owner.show();editor->take_focus();
    auto* parent=Fl_Group::current();Fl_Group::current(nullptr);
    fltk_utils::ModelessPopup popup(210,60);auto* action=new Fl_Button(8,8,90,30,"Action");popup.end();Fl_Group::current(parent);
    bool invoked=false;action->callback([](Fl_Widget*,void* p) {*static_cast<bool*>(p)=true;},&invoked);
    const auto original=Fl::event_dispatch();Fl::event_dispatch(chained);
    popup.popup(owner,owner.x_root()+20,owner.y_root()+20);
    require(Fl::focus()==editor,"Modeless popup stole editor keyboard focus");
    require(popup.shown() && !Fl::modal() && !Fl::grab(),"Modeless popup created a modal/grab");
    Fl::event_dispatch()(FL_PUSH,&popup);require(popup.shown() && events==1,"Inside dispatch did not chain");
    action->do_callback();require(invoked && popup.shown(),"Action needs a nested event loop");
    Fl::event_dispatch()(FL_PUSH,&owner);require(!popup.shown() && events==2 && Fl::event_dispatch()==chained,"Outside press was swallowed or dispatcher leaked");
    popup.popup(owner,owner.x_root()+20,owner.y_root()+20);Fl::e_keysym=FL_Escape;Fl::event_dispatch()(FL_KEYDOWN,&popup);
    require(!popup.shown() && Fl::event_dispatch()==chained,"Escape did not dismiss and restore");
    Fl::event_dispatch(original);popup.popup(owner,owner.x_root()+20,owner.y_root()+20);owner.hide();const auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(1);
    while(popup.shown() && std::chrono::steady_clock::now()<deadline) Fl::wait(.01);
    require(!popup.shown(),"Owner close left an orphan popup");
    Fl::event_dispatch(original);std::cout<<"PASS modeless popup ownership, commands, Escape, outside forwarding and dispatch restoration\n";return 0;
 } catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
}
