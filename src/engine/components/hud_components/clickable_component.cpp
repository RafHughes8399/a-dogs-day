#include "component.h"
const type_config::click_payload& components::clickable_component::get_payload() const{
    return payload_;
}

size_t components::clickable_component::get_action() const{
    return action_;
}
size_t type_config::recipe_choice::get_food_id() const{
    return food_id_;
}
int type_config::page_turn::get_direction() const{
    return direction_;
}
size_t type_config::category_choice::get_category() const{
    return category_;
}
const items::item_ref& type_config::item_choice::get_ref() const{
    return ref_;
}
