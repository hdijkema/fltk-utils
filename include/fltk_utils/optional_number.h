// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <FL/Fl_Spinner.H>
#include <optional>
#include <string>
namespace fltk_utils {
// Native FLTK spinner with an empty value, locale-independent dot/comma input
// and clamped repeat buttons. Host owns inherited controls through the FLTK parent.
// GUI thread. Invalid/incomplete text stays editable; value() throws instead of
// silently converting it to zero. Empty text returns nullopt. Setter is silent.
class OptionalNumber : public Fl_Spinner {
public:
    OptionalNumber(int x,int y,int width,int height,const char* label=nullptr);
    std::optional<double> value() const;
    void value(std::optional<double> number);
    void step(double amount); // Finite positive increment; preserves edited text.
    double step() const { return Fl_Spinner::step(); }
    void precision(int digits); // 0..9 display decimals; trailing zeroes omitted.
    Fl_Input& input() { return input_; } // Borrowed; do not replace its callback.
private:
    int digits_=3;
    std::optional<double> number_;
    std::string rendered_;
    bool own_value_=false; // Unedited setters retain precision beyond their label.
    static void changed(Fl_Widget*,void*);
};
}
