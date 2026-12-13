// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/modeless_popup.h>
#include <FL/Fl.H>
#include <algorithm>
#include <stdexcept>
namespace fltk_utils {
namespace {
ModelessPopup* visible_popup=nullptr;
Fl_Event_Dispatch previous=nullptr;
}
ModelessPopup::ModelessPopup(int width,int height) : Fl_Double_Window(width,height) {
    clear_border();set_non_modal();box(FL_BORDER_BOX);color(FL_BACKGROUND_COLOR);
}
ModelessPopup::~ModelessPopup() {hide();}
// Restore only our own dispatcher, leaving a newer host/nested-menu hook alone.
void ModelessPopup::hide() {
    if(visible_popup==this) {
        visible_popup=nullptr;Fl::remove_timeout(check,this);
        if(Fl::event_dispatch()==dispatch) Fl::event_dispatch(previous);
    }
    Fl_Double_Window::hide();owner_.reset();
}
void ModelessPopup::popup(Fl_Window& owner,int root_x,int root_y) {
    if(!owner.shown()) throw std::invalid_argument("Modeless popup requires a shown owner");
    if(visible_popup) visible_popup->hide();
    owner_=std::make_unique<Fl_Widget_Tracker>(&owner);
    int x,y,width,height;Fl::screen_work_area(x,y,width,height,owner.screen_num());
    position(std::clamp(root_x,x,std::max(x,x+width-w())),std::clamp(root_y,y,std::max(y,y+height-h())));
    // Keep document typing in its current editor until a popup child is clicked.
    Fl_Widget_Tracker focus(Fl::focus());
    // FLTK derives transient ownership from the current first native window.
    Fl::first_window(&owner);show();
    if(!focus.deleted()) Fl::focus(focus.widget());
    if(Fl::event_dispatch()!=dispatch) previous=Fl::event_dispatch();
    visible_popup=this;Fl::event_dispatch(dispatch);Fl::add_timeout(.05,check,this);
}
// Windows FLTK deliberately hides/re-shows surviving nonmodal owned windows
// when their owner closes. This transient UI must never resurrect as an orphan.
void ModelessPopup::show() {
    if(owner_ && !owner_->deleted() && static_cast<Fl_Window*>(owner_->widget())->shown()) Fl_Double_Window::show();
}
void ModelessPopup::check(void* value) {
    auto& popup=*static_cast<ModelessPopup*>(value);
    if(!popup.owner_ || popup.owner_->deleted() || !static_cast<Fl_Window*>(popup.owner_->widget())->shown()) popup.hide();
    else Fl::repeat_timeout(.05,check,value);
}
// Outside dismissal must happen before FLTK routes the press. Unlike a modal
// palette, it forwards that same press so the user can place a document caret.
int ModelessPopup::dispatch(int event,Fl_Window* target) {
    const auto chain=previous;auto* popup=visible_popup;
    if(popup && !Fl::grab() && !Fl::modal()) {
        const bool outside=target!=popup && (!target || target->top_window()!=popup);
        if(event==FL_KEYDOWN && Fl::event_key()==FL_Escape) {popup->hide();return 1;}
        if(event==FL_PUSH && outside) popup->hide();
    }
    return chain ? chain(event,target) : Fl::handle_(event,target);
}
int ModelessPopup::handle(int event) {
    if(event==FL_CLOSE || (event==FL_KEYDOWN && Fl::event_key()==FL_Escape)) {hide();return 1;}
    return Fl_Double_Window::handle(event);
}
}
