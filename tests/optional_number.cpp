// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/optional_number.h>
#include <FL/Fl_Double_Window.H>
#include <cmath>
#include <iostream>
#include <stdexcept>
void require(bool value,const char* message) { if(!value) throw std::runtime_error(message); }
// Exercise the actual embedded input/repeat callbacks, not a second numeric model.
int main() {
    try {
        Fl_Double_Window window(300,100);
        auto* field=new fltk_utils::OptionalNumber(20,20,180,28); field->range(0,20); field->step(.5);
        int changes=0; field->callback([](Fl_Widget*,void* p) { ++*static_cast<int*>(p); },&changes);
        window.end();
        require(!field->value(),"Empty spinner became zero");
        field->value(0); require(field->value()==0 && changes==0,"Explicit zero/setter semantics changed");
        field->input().value("12,5"); field->input().do_callback();
        require(field->value()==12.5 && changes==1,"Decimal comma input did not notify once");
        field->child(1)->do_callback(); require(field->value()==13 && changes==2,"Native up button lost typed value");
        field->value(20); field->child(1)->do_callback(); require(field->value()==20,"Upper bound wrapped");
        field->value({}); field->child(2)->do_callback(); require(field->value()==0,"Empty downward step lost explicit zero");
        for(const auto* text : {"wat","1,2.3","nan","inf","21","-1"}) {
            field->input().value(text); field->input().do_callback();
            bool invalid=false; try { (void)field->value(); } catch(const std::invalid_argument&) { invalid=true; }
            require(invalid,"Invalid input was silently coerced");
            field->child(1)->do_callback(); require(std::string(field->input().value())==text,"Arrow discarded invalid text");
        }
        field->input().value("  +0,375 "); require(field->value()==.375,"Whitespace/plus parse failed");
        field->step(.1); require(field->value()==.375,"Changing step rewrote input");
        field->value({}); field->input().do_callback(); require(!field->value(),"Clearing did not retain absence");
        field->value(1./240); require(field->value()==1./240,"Unedited formatting rounded the authored value");
        field->precision(1); require(field->value()==1./240,"Display precision changed an unedited value");
        field->input().value("0"); field->input().do_callback(); require(field->value()==0,"An explicit edited zero reused the prior exact value");
        field->resize(30,35,220,32); require(field->input().x()==30 && field->input().h()==32,"Native resize broke child geometry");
        std::cout<<"PASS empty/explicit zero, decimal comma, native repeat callbacks, bounds and invalid edits\n";
    } catch(const std::exception& error) { std::cerr<<error.what()<<'\n'; return 1; }
}
