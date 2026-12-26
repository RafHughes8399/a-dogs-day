#include "config/cafe_config.h"
#include "config/entity_config.h"
#include "hud_layout.hpp"
#include "component.h"
#include "component_managers.hpp"
#include "component_helpers.hpp"
#include "config/config.h"
#include "entity.h"
#include "sprite.h"
#include "system.h"
#include "texture.h"
#include <raylib.h>
#include <vector>

// qualified with ecs_entities:: so a name that doesn't match a declaration in
// entity.h is a compile error here, not an undefined symbol at link time
    // ! left right, parallel to level_config::directions
    // * TEMP HELPER UNTIL UNIQUE DOG ART IS IN PLACE
    std::vector<sprite::sprite> build_mack_sprites(){
        std::vector<sprite::sprite> sprites;
        sprites.push_back(sprite_builders::build_dog_sprite(textures::mack_left,
            entity_config::mack_left_path, entity_config::mack_across_attributes));
        sprites.push_back(sprite_builders::build_dog_sprite(textures::mack_right,
            entity_config::mack_right_path, entity_config::mack_across_attributes));
        return sprites;
    }


void ecs_entities::build_player(size_t player_id, size_t cursor_id){
    // build control components, start with the array keys,
    component_helpers::add_entity_key_input_component(player_id, game_config::player_controls);
    // build the cursor,
    // ?  do we need an attachment compnent, a has_a_component ? that way we can manage destruction properly
    build_cursor(cursor_id);
}
void ecs_entities::build_dog(size_t id, Vector2 position,
        const std::vector<std::vector<sprite::sprite>>& sprites, hitbox::hitbox dog_hitbox,
        size_t kind, float reach, state_machine::state_machine machine){
    component_helpers::add_entity_positional_component(id, position);

    std::vector<components::renderable_component::sprite_part> body_parts;
    for(const auto & part : sprites){
       body_parts.push_back(component_builders::build_entity_sprite_part(part, level_config::directions::right));
    }
    component_helpers::add_entity_renderable_component(id, body_parts);

    std::vector<hitbox::hitbox> hitboxes = {dog_hitbox, dog_hitbox};
    component_helpers::add_entity_collision_component(id,
        component_builders::build_entity_hitbox_component(hitboxes,
            level_config::directions::right));

    component_helpers::add_entity_movement_component(id, dog_config::dog_move_speed,
        level_config::direction_scalars[level_config::directions::right]);

    component_helpers::add_entity_selectable_component(id, kind);

    component_helpers::add_entity_state_machine_component(id, std::move(machine));
    auto state_machine_component = component_managers::entity_state_machine_manager_.get_component(id);
    auto initial_state = dynamic_cast<state::interaction_state*>(
        state_machine_component->get_machine().get_current_state());
    component_helpers::add_entity_interactor_component(id, reach, std::nullopt,
        initial_state ? initial_state->get_interactions() : interaction_config::empty_interactor);
}
    void ecs_entities::build_khiri(size_t id){
        auto tail_width = entity_config::khiri_tail_attributes[entity_config::frame_width];
        auto body_width = entity_config::khiri_body_attributes[entity_config::frame_width];
        auto head_width = entity_config::khiri_head_attributes[entity_config::frame_width];

        auto head_left = sprite_builders::build_dog_part_sprite(textures::khiri_head_left, entity_config::khiri_head_left_path, entity_config::khiri_head_attributes, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::khiri_body_left, entity_config::khiri_body_left_path, entity_config::khiri_body_attributes, {head_width - 8, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::khiri_tail_left, entity_config::khiri_tail_left_path, entity_config::khiri_tail_attributes, {head_width + body_width - 8, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::khiri_tail_right, entity_config::khiri_tail_right_path, entity_config::khiri_tail_attributes, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::khiri_body_right, entity_config::khiri_body_right_path, entity_config::khiri_body_attributes, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::khiri_head_right, entity_config::khiri_head_right_path, entity_config::khiri_head_attributes, {tail_width + body_width - 8, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };

        build_dog(id, level_config::khiri_start, sprites,
            hitbox_builders::build_dog_across_hitbox(level_config::khiri_start),
            entity_config::selectable_kinds::player_dog_kind, dog_config::dog_reach,
            state_machine_builders::build_player_state_machine());
    }
    void ecs_entities::build_mack(size_t id){
        auto tail_width = entity_config::mack_tail_attributes[entity_config::frame_width];
        auto body_width = entity_config::mack_body_attributes[entity_config::frame_width];
        auto head_width = entity_config::mack_head_attributes[entity_config::frame_width];

        auto head_left = sprite_builders::build_dog_part_sprite(textures::mack_head_left, entity_config::mack_head_left_path, entity_config::mack_head_attributes, {0, -2});
        auto body_left = sprite_builders::build_dog_part_sprite(textures::mack_body_left, entity_config::mack_body_left_path, entity_config::mack_body_attributes, {head_width - 12, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::mack_tail_left, entity_config::mack_tail_left_path, entity_config::mack_tail_attributes, {head_width + body_width - 12, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::mack_tail_right, entity_config::mack_tail_right_path, entity_config::mack_tail_attributes, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::mack_body_right, entity_config::mack_body_right_path, entity_config::mack_body_attributes, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::mack_head_right, entity_config::mack_head_right_path, entity_config::mack_head_attributes, {tail_width + body_width - 12, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };

        build_dog(id, level_config::mack_start, sprites,
            hitbox_builders::build_dog_across_hitbox(level_config::mack_start),
            entity_config::selectable_kinds::player_dog_kind, dog_config::dog_reach,
            state_machine_builders::build_player_state_machine());
    }

// TODO (25 / 8 / 26) mack's art stands in until npc dog sprites exist
// TODO (28 / 8 / 26) - update to take in a sprite 
void ecs_entities::build_customer_dog(size_t id, Vector2 position,
    const std::vector<std::vector<sprite::sprite>>& sprites, hitbox::hitbox customer_hitbox){
    build_dog(id, position, std::move(sprites), customer_hitbox,
    entity_config::selectable_kinds::customer_dog_kind, dog_config::dog_reach,
    state_machine_builders::build_customer_state_machine());}
    //**
    
    // .
    // .
    // .
    // build duck_hunt_dog();
    //  */
    void ecs_entities::build_tex(size_t id, Vector2 position){
        auto tail_width = entity_config::mack_tail_attributes[entity_config::frame_width];
        auto body_width = entity_config::mack_body_attributes[entity_config::frame_width];
        auto head_width = entity_config::mack_head_attributes[entity_config::frame_width];

        auto head_left = sprite_builders::build_dog_part_sprite(textures::mack_head_left, entity_config::mack_head_left_path, entity_config::mack_head_attributes, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::mack_body_left, entity_config::mack_body_left_path, entity_config::mack_body_attributes, {head_width, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::mack_tail_left, entity_config::mack_tail_left_path, entity_config::mack_tail_attributes, {head_width + body_width, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::mack_tail_right, entity_config::mack_tail_right_path, entity_config::mack_tail_attributes, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::mack_body_right, entity_config::mack_body_right_path, entity_config::mack_body_attributes, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::mack_head_right, entity_config::mack_head_right_path, entity_config::mack_head_attributes, {tail_width + body_width, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_customer_dog(id, position, sprites,
            hitbox_builders::build_dog_across_hitbox(position));
    }
    void ecs_entities::build_garfield(size_t id, Vector2 position){
        auto tail_width = entity_config::khiri_tail_attributes[entity_config::frame_width];
        auto body_width = entity_config::khiri_body_attributes[entity_config::frame_width];
        auto head_width = entity_config::khiri_head_attributes[entity_config::frame_width];

        auto head_left = sprite_builders::build_dog_part_sprite(textures::khiri_head_left, entity_config::khiri_head_left_path, entity_config::khiri_head_attributes, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::khiri_body_left, entity_config::khiri_body_left_path, entity_config::khiri_body_attributes, {head_width, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::khiri_tail_left, entity_config::khiri_tail_left_path, entity_config::khiri_tail_attributes, {head_width + body_width, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::khiri_tail_right, entity_config::khiri_tail_right_path, entity_config::khiri_tail_attributes, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::khiri_body_right, entity_config::khiri_body_right_path, entity_config::khiri_body_attributes, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::khiri_head_right, entity_config::khiri_head_right_path, entity_config::khiri_head_attributes, {tail_width + body_width, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_dog(id, position, sprites, hitbox_builders::build_dog_across_hitbox(position),
            entity_config::selectable_kinds::customer_dog_kind, dog_config::dog_reach,
            state_machine_builders::build_customer_state_machine());
    }

// TODO (28 / 8 / 26) - update to take in a sprite 
void ecs_entities::build_waiter_dog(size_t id, Vector2 position,
    const std::vector<std::vector<sprite::sprite>>& sprites, hitbox::hitbox waiter_hitbox){
    // build the dog for the base components
    build_dog(id, position, sprites, waiter_hitbox,
        entity_config::selectable_kinds::waiter_dog_kind, dog_config::dog_reach,
        state_machine_builders::build_waiter_state_machine());
    auto hitbox = component_managers::entity_collision_manager_.get_component(id);
    auto& hitboxes = hitbox->get_hitbox_component();
    auto dog_box = hitboxes.get_hitbox().get_box();
    auto side = hitboxes.get_hitbox_index() == level_config::directions::left ? -1.0f : 1.0f;
    auto half_width = dog_box.width * 0.5f;
    Vector2 offset = {
        half_width + (half_width * side) - (entity_config::food_width * 0.5f) + (side * ((entity_config::food_width * 0.5f) - entity_config::food_carry_offset.x)),
        (dog_box.height * 0.2f) - (entity_config::food_height * 0.5f) + entity_config::food_carry_offset.y};

    auto waiter_position = component_managers::entity_positional_manager_.get_component(id);
    component_helpers::add_entity_carrier_component(id, position, waiter_position->get_position_pointer(), offset);
}

    void ecs_entities::build_gianluca(size_t id, Vector2 position){
        auto tail_width = entity_config::gianluca_tail_attributes[entity_config::frame_width];
        auto body_width = entity_config::gianluca_body_attributes[entity_config::frame_width];
        auto head_width = entity_config::gianluca_head_attributes[entity_config::frame_width] - 5;

        auto head_left = sprite_builders::build_dog_part_sprite(textures::gianluca_head_left, entity_config::gianluca_head_left_path, entity_config::gianluca_head_attributes, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::gianluca_body_left, entity_config::gianluca_body_left_path, entity_config::gianluca_body_attributes, {head_width, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::gianluca_tail_left, entity_config::gianluca_tail_left_path, entity_config::gianluca_tail_attributes, {head_width + body_width, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::gianluca_tail_right, entity_config::gianluca_tail_right_path, entity_config::gianluca_tail_attributes, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::gianluca_body_right, entity_config::gianluca_body_right_path, entity_config::gianluca_body_attributes, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::gianluca_head_right, entity_config::gianluca_head_right_path, entity_config::gianluca_head_attributes, {tail_width + body_width, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_waiter_dog(id, position, sprites, hitbox_builders::build_gianluca_hitbox(position));
    }
    void ecs_entities::build_lionel(size_t id, Vector2 position){
        auto tail_width = entity_config::lionel_tail_attributes[entity_config::frame_width];
        auto body_width = entity_config::lionel_body_attributes[entity_config::frame_width];
        auto head_width = entity_config::lionel_head_attributes[entity_config::frame_width];

        auto head_left = sprite_builders::build_dog_part_sprite(textures::lionel_head_left, entity_config::lionel_head_left_path, entity_config::lionel_head_attributes, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::lionel_body_left, entity_config::lionel_body_left_path, entity_config::lionel_body_attributes, {head_width - 21, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::lionel_tail_left, entity_config::lionel_tail_left_path, entity_config::lionel_tail_attributes, {head_width - 21 + body_width - 3, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::lionel_tail_right, entity_config::lionel_tail_right_path, entity_config::lionel_tail_attributes, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::lionel_body_right, entity_config::lionel_body_right_path, entity_config::lionel_body_attributes, {tail_width - 3, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::lionel_head_right, entity_config::lionel_head_right_path, entity_config::lionel_head_attributes, {tail_width + body_width -21, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_waiter_dog(id, position, sprites, hitbox_builders::build_lionel_hitbox(position));
    }
//**
// build_saba()
// build tex()



void ecs_entities::build_cursor(size_t id){
    // positional component
    component_helpers::add_entity_positional_component(id, GetMousePosition());
    component_helpers::add_entity_mouse_input_component(id, game_config::cursor_controls);
    std::vector<sprite::sprite> sprites = {sprite_builders::build_cursor_sprite()};
    std::vector<components::renderable_component::sprite_part> bodies = {component_builders::build_entity_sprite_part(sprites, 0)};
    component_helpers::add_entity_renderable_component(id, bodies);

    std::vector<hitbox::hitbox> hitboxes = {hitbox_builders::build_cursor_hitbox(GetMousePosition())};
    component_helpers::add_entity_collision_component(id,
        component_builders::build_entity_hitbox_component(hitboxes, 0));
    auto cursor_position = component_managers::entity_positional_manager_.get_component(id);
    component_helpers::add_entity_carrier_component(id, GetMousePosition(), cursor_position->get_position_pointer(), Vector2Zero());
    events::cursor_created created{id};
    event_interface::execute_event(created);
}
void ecs_entities::build_decoration(size_t id, Vector2 position,
    sprite::sprite decoration_sprite, hitbox::hitbox decoration_hitbox){
    component_helpers::add_entity_positional_component(id, position);

    std::vector<sprite::sprite> sprites = {decoration_sprite};
    std::vector<components::renderable_component::sprite_part> bodies = {
        component_builders::build_entity_sprite_part(sprites, 0)};
    component_helpers::add_entity_renderable_component(id, bodies);

    std::vector<hitbox::hitbox> hitboxes = {decoration_hitbox};
    component_helpers::add_entity_collision_component(id,
        component_builders::build_entity_hitbox_component(hitboxes, 0));

    component_helpers::add_entity_selectable_component(id,
        entity_config::selectable_kinds::decoration_kind);
    auto panel = hud_layout::decoration_panel(decoration_hitbox.get_box());
    auto hud_sprite = sprite_builders::build_decoration_nine_sprite(Rectangle{0.0f, 0.0f, panel.width, panel.height});
    component_helpers::add_hud_component(id, hud_sprite, Vector2{panel.x - position.x, panel.y - position.y});
}
    void ecs_entities::build_test_decoration(size_t id, Vector2 position){
        build_decoration(id, position,
            sprite_builders::build_test_decoration_sprite(entity_config::test_decoration_attributes),
            hitbox_builders::build_test_decoration_hitbox(position));
        component_helpers::add_entity_selectable_component(id,
            entity_config::selectable_kinds::decoration_kind);
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::test_decoration});
    }
    void ecs_entities::build_conversation_pit(size_t id, Vector2 position){
        build_decoration(id, position,
            sprite_builders::build_conversation_pit(),
            hitbox_builders::build_conversation_pit_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::conversation_pit});
        // a clickable component perhaps ?
    }
    void ecs_entities::build_gargoyle(size_t id, Vector2 position){
        build_decoration(id, position,
            sprite_builders::build_gargoyle(),
            hitbox_builders::build_gargoyle_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::gargoyle});
        // a clickable component perhaps ?
    }
    void ecs_entities::build_pavlov(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_pavlov(), hitbox_builders::build_pavlov_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::pavlov});
    }
    void ecs_entities::build_polish_cow(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_polish_cow(), hitbox_builders::build_polish_cow_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::polish_cow});
    }
    void ecs_entities::build_poker_table(size_t id, Vector2 position){
        build_decoration(id, position,
            sprite_builders::build_poker_table(),
        hitbox_builders::build_poker_table_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::poker_table});
    }
    void ecs_entities::build_dog_painting(size_t id, Vector2 position){
        build_decoration(id, position,
        sprite_builders::build_dog_painting(),
        hitbox_builders::build_dog_painting_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::dog_painting});
    }
    void ecs_entities::build_ficus_lytra(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_ficus_lytra(), hitbox_builders::build_ficus_lytra_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::ficus_lytra});
    }
    void ecs_entities::build_frangipani(size_t id, Vector2 position){
        build_decoration(id, position,
        sprite_builders::build_frangipani(),
        hitbox_builders::build_frangipani_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::frangipani});
    }
    void ecs_entities::build_daft_pug(size_t id, Vector2 position){
        build_decoration(id, position,
        sprite_builders::build_daft_pug(),
        hitbox_builders::build_daft_pug_hitbox(position));
        component_helpers::add_entity_item_component(id, items::item_ref{entity_config::decoration_category, entity_config::decorations::daft_pug});
    }
    // TODO move this function, wtf is it doing here 
void ecs_entities::build_hud_root(size_t id, Vector2 position, sprite::nine_sprite& panel){
    component_helpers::add_entity_positional_component(id, position);
    component_helpers::add_hud_component(id, panel);
}

void ecs_entities::build_station(size_t id, Vector2 position,
    sprite::sprite station_sprite, hitbox::hitbox station_hitbox,
    float station_reach, std::array<std::optional<Vector2>, DIRECTIONS> offsets, std::vector<size_t> interactable_interactions){
    build_decoration(id, position, station_sprite, station_hitbox);
    component_helpers::add_entity_selectable_component(id,
        entity_config::selectable_kinds::station_kind);
    auto hitbox = component_managers::entity_collision_manager_.get_component(id);
    Rectangle box = hitbox->get_hitbox_component().get_hitbox().get_box();
    component_helpers::create_offset_position_list(box, offsets);
    component_helpers::add_entity_interactable_component(id, station_reach, offsets, interactable_interactions);
}

void ecs_entities::build_cooking_station(size_t id, Vector2 position,
    sprite::sprite station_sprite, hitbox::hitbox station_hitbox,
    float station_reach, std::array<std::optional<Vector2>, DIRECTIONS> offsets, std::vector<recipe::recipe> recipes){
        build_station(id, position, station_sprite, station_hitbox, station_reach, offsets, interaction_config::cooking_station_interactee);        
        auto hud_frame = sprite_builders::build_cooking_station_nine_sprite();
        component_helpers::add_entity_recipes_component(id, recipes);
        component_helpers::add_entity_state_machine_component(id,
            state_machine_builders::build_cooking_station_state_machine());
        component_helpers::add_hud_panel(id, hud_frame, hud_config::cook_station_hud_offset);
    }
    void ecs_entities::build_counter(size_t id, Vector2 position, sprite::sprite sprite){
        build_station(id, position,
            sprite,
            hitbox_builders::build_food_counter_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt}, interaction_config::counter_interactee);
        
        // TODO 22/12 define a storage position offset for the counter and apply it based on the counter width and height
        // TODO pending config changes
        auto storage_position = Vector2Add(position, Vector2{level_config::edge_weight * 0.4f, level_config::edge_weight * 0.25f});
        component_helpers::add_entity_food_storage_component(id, entity_config::counter_storage_capcity, storage_position);

        // here build the hud text component for it. the overaching hud component should already exist 
        
    }
        void ecs_entities::build_wooden_food_counter(size_t id, Vector2 position){
            build_counter(id, position, sprite_builders::build_wooden_food_counter_sprite());
        }
    void ecs_entities::build_table(size_t id, Vector2 position, sprite::sprite sprite){
        build_station(id, position,
            sprite,
            hitbox_builders::build_table_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt}, interaction_config::table_interactee);
            // for issue 123, pending counter work
            auto storage_position = Vector2Add(position, Vector2{level_config::edge_weight * 0.4f, level_config::edge_weight * 0.25f});
            component_helpers::add_entity_food_storage_component(id, 1 , storage_position);
    }
        void ecs_entities::build_dining_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_dining_table_sprite());
        }
        void ecs_entities::build_tiled_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_sprite());
        }
        void ecs_entities::build_test_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_test_table());
        }
        void ecs_entities::build_tiled_table_orange(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_orange_sprite());
        }
        void ecs_entities::build_tiled_table_red(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_red_sprite());
        }
        void ecs_entities::build_tiled_table_green(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_green_sprite());
        }
        void ecs_entities::build_tiled_table_blue(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_blue_sprite());
        }
        
    void ecs_entities::build_dishwasher(size_t id, Vector2 position){
        build_station(id, position,
            sprite_builders::build_dishwasher_sprite(),
            hitbox_builders::build_dishwasher_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right, std::nullopt, std::nullopt});
    }
    void ecs_entities::build_stove(size_t id, Vector2 position){
        build_cooking_station(id, position,
            sprite_builders::build_stove_sprite(),
            hitbox_builders::build_stove_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt},
            recipe_builders::build_recipes(recipe_config::stove_recipes));
        }
        void ecs_entities::build_oven(size_t id, Vector2 position){
            build_cooking_station(id, position,
                sprite_builders::build_oven_sprite(),
                hitbox_builders::build_oven_hitbox(position),
                entity_config::station_reach,
                {entity_config::station_slot_left, entity_config::station_slot_right,
                    std::nullopt, std::nullopt},
                    recipe_builders::build_recipes(recipe_config::oven_recipes));
                }
        void ecs_entities::build_espresso_station(size_t id, Vector2 position){
                    std::vector<recipe::recipe> recipes;
                    build_cooking_station(id, position,
                        sprite_builders::build_espresso_station_sprite(),
                        hitbox_builders::build_espresso_station_hitbox(position),
                        entity_config::station_reach,
                        {entity_config::station_slot_left, entity_config::station_slot_right,
                        std::nullopt, std::nullopt},
                        recipe_builders::build_recipes(recipe_config::espresso_station_recipes));
        }
    void ecs_entities::build_mini_fridge(size_t id, Vector2 position){
        std::vector<recipe::recipe> recipes;
        build_cooking_station(id, position,
            sprite_builders::build_mini_fridge_sprite(),
            hitbox_builders::build_mini_fridge_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt},
            recipe_builders::build_recipes(recipe_config::fridge_recipes));
    }
    void ecs_entities::build_bush(size_t id, Vector2 position){
        std::vector<recipe::recipe> recipes;
        build_cooking_station(id, position,
            sprite_builders::build_bush_sprite(),
            hitbox_builders::build_bush_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt},
            recipe_builders::build_recipes(recipe_config::bush_recipes));
    }
    void ecs_entities::build_chopping_board(size_t id, Vector2 position){
        std::vector<recipe::recipe> recipes;
        build_cooking_station(id, position,
            sprite_builders::build_chopping_board_sprite(),
            hitbox_builders::build_chopping_board_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt},
            recipe_builders::build_recipes(recipe_config::chopping_board_recipes));
    }
    /**
        // void build_stove();
    */

void ecs_entities::build_food(size_t id, Vector2 position, sprite::sprite food_sprite){
    component_helpers::add_entity_positional_component(id, position);

    std::vector<sprite::sprite> sprites = {food_sprite};
    std::vector<components::renderable_component::sprite_part> bodies = {
        component_builders::build_entity_sprite_part(sprites, 0)};
    component_helpers::add_entity_renderable_component(id, bodies);
    
}
    void ecs_entities::build_lasagna(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_lasagna_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::lasagna);
    }
    void ecs_entities::build_bone_biscuits(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::bone_biscuits));
        component_helpers::add_entity_food_component(id, entity_config::foods::bone_biscuits);
    }
    void ecs_entities::build_espresso(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_espresso_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::espresso);
    }
    void ecs_entities::build_pup_cup(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::pup_cup));
        component_helpers::add_entity_food_component(id, entity_config::foods::pup_cup);
    }
    void ecs_entities::build_cutlets(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_cutlets_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::cutlets);
    }
    void ecs_entities::build_boiled_chicken(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::boiled_chicken));
        component_helpers::add_entity_food_component(id, entity_config::foods::boiled_chicken);
    }
    void ecs_entities::build_risotto(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::risotto));
        component_helpers::add_entity_food_component(id, entity_config::foods::risotto);
    }
    void ecs_entities::build_carbonara(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::carbonara));
        component_helpers::add_entity_food_component(id, entity_config::foods::carbonara);
    }
    void ecs_entities::build_bird(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::bird));
        component_helpers::add_entity_food_component(id, entity_config::foods::bird);
    }
    void ecs_entities::build_sausage_on_a_stick(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::sausage_on_a_stick));
        component_helpers::add_entity_food_component(id, entity_config::foods::sausage_on_a_stick);
    }
    void ecs_entities::build_pork_knuckles(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::pork_knuckles));
        component_helpers::add_entity_food_component(id, entity_config::foods::pork_knuckles);
    }
    void ecs_entities::build_lemongrass(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::lemongrass));
        component_helpers::add_entity_food_component(id, entity_config::foods::lemongrass);
    }
    void ecs_entities::build_mutton(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_mutton_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::mutton);
    }
    void ecs_entities::build_muttoff(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_muttoff_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::muttoff);
    }
    void ecs_entities::build_prozac(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_prozac_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::prozac);
    }
    void ecs_entities::build_charpoocherie_board(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::charpoocherie_board));
        component_helpers::add_entity_food_component(id, entity_config::foods::charpoocherie_board);
    }
    void ecs_entities::build_cheddar(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::cheddar));
        component_helpers::add_entity_food_component(id, entity_config::foods::cheddar);
    }
    void ecs_entities::build_parmigiano(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::parmigiano));
        component_helpers::add_entity_food_component(id, entity_config::foods::parmigiano);
    }
    void ecs_entities::build_shishamo(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::shishamo));
        component_helpers::add_entity_food_component(id, entity_config::foods::shishamo);
    }
    void ecs_entities::build_rabbit_foot(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::rabbit_foot));
        component_helpers::add_entity_food_component(id, entity_config::foods::rabbit_foot);
    }
    void ecs_entities::build_brisket_leftovers(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::brisket_leftovers));
        component_helpers::add_entity_food_component(id, entity_config::foods::brisket_leftovers);
    }
    void ecs_entities::build_steak_leftovers(size_t id, Vector2 position){
        build_food(id, position, factories::food_factory::get_instance().build_food_sprite(entity_config::foods::steak_leftovers));
        component_helpers::add_entity_food_component(id, entity_config::foods::steak_leftovers);
    }
    void ecs_entities::build_escargot(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_escargot_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::escargot);
    }
    void ecs_entities::build_tiger_pie(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_tiger_pie_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::tiger_pie);
    }
    void ecs_entities::build_sandvich(size_t id, Vector2 position){
        build_food(id, position, sprite_builders::build_sandvich_sprite());
        component_helpers::add_entity_food_component(id, entity_config::foods::sandvich);
    }

// position and renderable only - no hitbox, so it is never in the spatial index
// and is_entity_in_frame never culls it
void ecs_entities::build_background(size_t id){
    component_helpers::add_entity_positional_component(id, Vector2{0.0f, 0.0f});
    std::vector<sprite::sprite> sprites = {sprite_builders::build_background_sprite()};
    
    std::vector<components::renderable_component::sprite_part> bodies = {component_builders::build_entity_sprite_part(sprites, 0)};
    component_helpers::add_entity_renderable_component(id, bodies);
}
