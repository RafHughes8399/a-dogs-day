#include "component.h"
size_t components::hud_text_component::length(){
    return text_.length();
}
text::text& components::hud_text_component::get_text(){
    return text_;
}

void components::hud_text_component::set_text(std::string& text){
    text_.set_text(text);
}