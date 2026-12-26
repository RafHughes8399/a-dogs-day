#include "hud_systems.hpp"
#include "system.h"
#include <string>

void hud_systems::text_system::render(){
    auto camera = systems::rendering_system::get_instance().get_camera();
    for(auto it = component_managers::hud_text_manager_.begin(); it != component_managers::hud_text_manager_.end(); ++it){
        auto position = component_managers::hud_positional_manager_.get_component(it->first);
        if(not position){ continue; }
        it->second.render(GetWorldToScreen2D(position->get_position(), camera));
    }
}

void hud_systems::text_system::update_counter_text(size_t counter_id){
    auto storage = component_managers::entity_food_storage_manager_.get_component(counter_id);
    auto hud = component_managers::hud_manager_.get_component(counter_id);
    if(not storage or not hud){ return; }

    auto count = storage->total();
    auto count_str = count == 0 ? "" : std::to_string(count);
    for(auto element : hud->get_elements()){
        if(auto text = component_managers::hud_text_manager_.get_component(element)){
            text->set_text(count_str);
        }
    }
}
