#include "component_managers.hpp"
#include "entity_systems/entity_systems.hpp"
#include "system.h"

void systems::animation_system::update(float delta, int frame_n){
    (void) delta;
    (void) frame_n;
    for(const auto& animation : current_animations_){
    // advance the frame of the animation based on play speed and such 
        // check the new frame, if at the end of the animation do either
            // reset to 0 if loop
            // kill the animation if completed
    }
}
void systems::animation_system::clear(){
    current_animations_.clear();
}
void systems::animation_system::on_destroyed_entity(const events::remove_entity& event){
    destroy_animations(event.get_id());
}
void systems::animation_system::on_play_animation(const events::play_animation& event){
    auto entity_renderable_cmp = component_managers::entity_renderable_manager_.get_component(event.get_renderable_id());
    auto hud_renderable_cmp = component_managers::entity_renderable_manager_.get_component(event.get_renderable_id());
    if(not entity_renderable_cmp or not hud_renderable_cmp) {return;}
    create_animation(event.get_animation_id(), event.get_renderable_id(), event.get_sprite_ptr());
}

void systems::animation_system::on_pause_animaition(const events::pause_animation& event){
    destroy_animation(event.get_animation_id(), event.get_renderable_id());
}

void systems::animation_system::create_animation(size_t animation_id, size_t renderable_id, const sprite::sprite* sprite_ptr){
    // do a lookup on the encylopedia, tbd
    // actually we can lookup on the sprite instead of the animation encuploypedia, 
    // so really instead we must buld out that
    // however i the animation object already has all the data then we needent duplicate it ? 
    current_animations_.emplace_back(animation{});
}
void systems::animation_system::destroy_animations(size_t renderable_id){
    std::erase_if(current_animations_, [renderable_id](const auto& animation) -> bool {
        return animation.renderable_id_ == renderable_id;
    }); 
}
void systems::animation_system::destroy_animation(size_t animation_id, size_t renderable_id){
    std::erase_if(current_animations_, [renderable_id, animation_id](const auto& animation) -> bool {
        return animation.renderable_id_ == renderable_id
        and animation.animation_id_ == animation_id;
    }); 

}
