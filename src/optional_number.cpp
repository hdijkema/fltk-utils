// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_utils/optional_number.h>
#include <algorithm>
#include <charconv>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
namespace fltk_utils {
// Keep FLTK's owned input/buttons, arrow drawing, keyboard routing and resizing.
// Only numeric meaning and change notification differ from the standard spinner.
OptionalNumber::OptionalNumber(int x,int y,int width,int height,const char* label)
    : Fl_Spinner(x,y,width,height,label) {
    range(-1e9,1e9); wrap(0); input_.type(FL_NORMAL_INPUT); input_.value("");
    input_.when(FL_WHEN_CHANGED); input_.callback(changed,this);
    up_button_.callback(changed,this); down_button_.callback(changed,this);
}
// Reject incomplete, ambiguous or nonfinite text while keeping the original edit.
// Bounds apply to typed text as well as arrow changes; absence is independent.
std::optional<double> OptionalNumber::value() const {
    if(!std::isfinite(minimum()) || !std::isfinite(maximum()) || minimum()>maximum())
        throw std::invalid_argument("Invalid spinner bounds");
    std::string_view text(input_.value());
    while(!text.empty() && (text.front()==' ' || text.front()=='\t')) text.remove_prefix(1);
    while(!text.empty() && (text.back()==' ' || text.back()=='\t')) text.remove_suffix(1);
    if(text.empty()) return {};
    if(own_value_ && std::string_view(input_.value())==rendered_ && number_) {
        if(*number_<minimum() || *number_>maximum()) throw std::invalid_argument("Number is outside the allowed range");
        return number_;
    }
    if(text.front()=='+') text.remove_prefix(1);
    std::string normalized(text); std::replace(normalized.begin(),normalized.end(),',','.');
    double result=0;
    const auto parsed=std::from_chars(normalized.data(),normalized.data()+normalized.size(),result);
    if(parsed.ec!=std::errc{} || parsed.ptr!=normalized.data()+normalized.size() || !std::isfinite(result) ||
       !std::isfinite(minimum()) || !std::isfinite(maximum()) || minimum()>maximum() || result<minimum() || result>maximum())
        throw std::invalid_argument("Enter a number within the allowed range");
    return result;
}
// Formatting never uses the process locale or fires a callback. Retain the exact
// number until an actual input edit, so presentation precision cannot change it.
void OptionalNumber::value(std::optional<double> number) {
    if(!number) { input_.value(""); number_.reset(); rendered_.clear(); own_value_=true; return; }
    if(!std::isfinite(*number) || !std::isfinite(minimum()) || !std::isfinite(maximum()) ||
       minimum()>maximum() || *number<minimum() || *number>maximum()) throw std::invalid_argument("Number is outside the allowed range");
    std::ostringstream out; out.imbue(std::locale::classic()); out<<std::fixed<<std::setprecision(digits_)<<*number;
    auto text=out.str();
    if(text.find('.')!=std::string::npos) { while(text.back()=='0') text.pop_back(); if(text.back()=='.') text.pop_back(); }
    if(text=="-0") text="0";
    number_=number; rendered_=text; own_value_=true;
    input_.value(text.c_str());
}
// Native step() also changes input type/content; restore this editor's contract.
void OptionalNumber::step(double amount) {
    if(!std::isfinite(amount) || amount<=0) throw std::invalid_argument("Spinner step must be positive");
    const std::string text(input_.value()); Fl_Spinner::step(amount);
    input_.type(FL_NORMAL_INPUT); input_.value(text.c_str());
}
void OptionalNumber::precision(int digits) {
    if(digits<0 || digits>9) throw std::invalid_argument("Spinner precision must be 0 to 9");
    const auto number=value(); digits_=digits; value(number);
}
// Invalid edits remain visible for host validation; arrows never discard them.
// A repeat action changes once and then notifies the ordinary FLTK callback.
void OptionalNumber::changed(Fl_Widget* widget,void* context) {
    auto& field=*static_cast<OptionalNumber*>(context);
    if(widget==&field.input_) field.own_value_=false;
    if(widget!=&field.input_) {
        try {
            const auto before=field.value().value_or(std::clamp(0.,field.minimum(),field.maximum()));
            const double delta=widget==&field.up_button_ ? field.step() : -field.step();
            field.value(std::clamp(before+delta,field.minimum(),field.maximum()));
        } catch(const std::invalid_argument&) { /* Host callback reports the retained invalid edit. */ }
    }
    field.set_changed(); field.do_callback(FL_REASON_CHANGED);
}
}
