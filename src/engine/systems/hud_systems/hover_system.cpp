#include "animation_events.h"
#include "button_events.hpp"
#include "component_managers.hpp"
#include "config/animation_config.h"
#include "event_core.h"
#include "events.h"
#include "events_interface.h"
#include "config/game_config.h"
#include "hud_systems.hpp"
#include <memory>
#include "component_helpers.hpp"
void hud_systems::hover_system::hover(size_t id){
    if(static_cast<int>(id) == hovered_element_id_){ return; }
    if(hovered_element_id_ != game_config::empty_entity){
        events::pause_animation pause_previous{animation_config::hover_row, animation_config::base_row,
            static_cast<size_t>(hovered_element_id_)};
        event_interface::execute_event(pause_previous);
    }
    auto previous_hovered_element = hovered_element_id_;
    auto previous_hover_position = pre_hover_position;
    hovered_element_id_ = static_cast<int>(id);
    auto element = component_managers::hud_positional_manager_.get_component(id);
    if(not element) {return;}
    
    pre_hover_position = element->get_position();
    
    std::unique_ptr<events::event> button_hover = std::make_unique<events::button_hover>(hovered_element_id_, previous_hovered_element, previous_hover_position);
    event_interface::queue_event(button_hover);
}
void hud_systems::hover_system::on_removed_hud_element(const events::remove_hud_element& event){
    if(static_cast<int>(event.get_id()) == hovered_element_id_){
        unhover();
    }
}
void hud_systems::hover_system::unhover(){
    if(hovered_element_id_ == game_config::empty_entity){ return; }
    auto previous_hovered_element = hovered_element_id_;
    hovered_element_id_ = game_config::empty_entity;
    std::unique_ptr<events::event> button_hover = std::make_unique<events::button_hover>(hovered_element_id_, previous_hovered_element, pre_hover_position);
    
    pre_hover_position = game_config::dead_vector;
    event_interface::queue_event(button_hover);
}

// i think we would need an hover unregsiter cleanup kind of thing
void hud_systems::hover_system::unregister_hover_component(size_t entity){
    if(hovered_element_id_ != game_config::empty_entity and static_cast<size_t>(hovered_element_id_) == entity){
        unhover();
    }
    component_helpers::unregister_hud_hoverable_component(entity);
}