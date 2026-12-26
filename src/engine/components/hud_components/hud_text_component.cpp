#include "component.h"
Color& components::hud_text_component::get_tint(){
    return tint_;
}
float components::hud_text_component::get_font_size(){
    return font_size_;
}
float components::hud_text_component::get_spacing(){
    return spacing_;
} 
Font& components::hud_text_component::get_font(){
    return font_;
}
size_t components::hud_text_component::length(){
    return text_.length();
}
text::text& components::hud_text_component::get_text(){
    return text_;
}

void components::hud_text_component::set_text(std::string& text){
    text_.set_text(text);
}

void components::hud_text_component::render(Vector2 position){
    text_.render(font_, position, font_size_, spacing_, tint_);
}
