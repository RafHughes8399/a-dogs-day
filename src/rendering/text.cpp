#include "text.hpp"

const char* text::text::get_char_star_text() const{
    return text_.c_str();
} 
std::string& text::text::get_string_text(){
    return text_;
}
size_t text::text::length() const{
    return text_.length();
}

void text::text::set_text(std::string new_text){
    text_ = new_text;
} 