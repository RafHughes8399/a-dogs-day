#include "config/cafe_config.h"
#include "config/entity_config.h"
#include "hitbox.h"
#include "hud_layout.hpp"
#include "component.h"
#include "component_managers.hpp"
#include "component_helpers.hpp"
#include "config/config.h"
#include "entity.h"
#include "item_ref.h"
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
            entity_config::mack_left_path, entity_config::mack_across_frame));
        sprites.push_back(sprite_builders::build_dog_sprite(textures::mack_right,
            entity_config::mack_right_path, entity_config::mack_across_frame));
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
        auto tail_width = entity_config::khiri_tail_frame.x;
        auto body_width = entity_config::khiri_body_frame.x;
        auto head_width = entity_config::khiri_head_frame.x;

        auto head_left = sprite_builders::build_dog_part_sprite(textures::khiri_head_left, entity_config::khiri_head_left_path, entity_config::khiri_head_frame, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::khiri_body_left, entity_config::khiri_body_left_path, entity_config::khiri_body_frame, {head_width - 8, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::khiri_tail_left, entity_config::khiri_tail_left_path, entity_config::khiri_tail_frame, {head_width + body_width - 8, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::khiri_tail_right, entity_config::khiri_tail_right_path, entity_config::khiri_tail_frame, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::khiri_body_right, entity_config::khiri_body_right_path, entity_config::khiri_body_frame, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::khiri_head_right, entity_config::khiri_head_right_path, entity_config::khiri_head_frame, {tail_width + body_width - 8, 0});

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
        auto tail_width = entity_config::mack_tail_frame.x;
        auto body_width = entity_config::mack_body_frame.x;
        auto head_width = entity_config::mack_head_frame.x;

        auto head_left = sprite_builders::build_dog_part_sprite(textures::mack_head_left, entity_config::mack_head_left_path, entity_config::mack_head_frame, {0, -2});
        auto body_left = sprite_builders::build_dog_part_sprite(textures::mack_body_left, entity_config::mack_body_left_path, entity_config::mack_body_frame, {head_width - 12, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::mack_tail_left, entity_config::mack_tail_left_path, entity_config::mack_tail_frame, {head_width + body_width - 12, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::mack_tail_right, entity_config::mack_tail_right_path, entity_config::mack_tail_frame, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::mack_body_right, entity_config::mack_body_right_path, entity_config::mack_body_frame, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::mack_head_right, entity_config::mack_head_right_path, entity_config::mack_head_frame, {tail_width + body_width - 12, 0});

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
void ecs_entities::build_customer_dog(size_t id, Vector2 position,
    const std::vector<std::vector<sprite::sprite>>& sprites, hitbox::hitbox customer_hitbox){
    build_dog(id, position, std::move(sprites), customer_hitbox,
    entity_config::selectable_kinds::customer_dog_kind, dog_config::dog_reach,
    state_machine_builders::build_customer_state_machine());}

    void ecs_entities::build_bottomley_potts(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_garfield(size_t id, Vector2 position){
        auto tail_width = entity_config::khiri_tail_frame.x;
        auto body_width = entity_config::khiri_body_frame.x;
        auto head_width = entity_config::khiri_head_frame.x;

        auto head_left = sprite_builders::build_dog_part_sprite(textures::khiri_head_left, entity_config::khiri_head_left_path, entity_config::khiri_head_frame, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::khiri_body_left, entity_config::khiri_body_left_path, entity_config::khiri_body_frame, {head_width, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::khiri_tail_left, entity_config::khiri_tail_left_path, entity_config::khiri_tail_frame, {head_width + body_width, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::khiri_tail_right, entity_config::khiri_tail_right_path, entity_config::khiri_tail_frame, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::khiri_body_right, entity_config::khiri_body_right_path, entity_config::khiri_body_frame, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::khiri_head_right, entity_config::khiri_head_right_path, entity_config::khiri_head_frame, {tail_width + body_width, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_dog(id, position, sprites, hitbox_builders::build_dog_across_hitbox(position),
            entity_config::selectable_kinds::customer_dog_kind, dog_config::dog_reach,
            state_machine_builders::build_customer_state_machine());
    }
    void ecs_entities::build_butch(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_hairy_maclary(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_ivy(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_jacques(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_minnie(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_molly(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_muffin_mclay(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_peg(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_saba(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_schnitzel_von_krum(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_snoopette(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_sookie(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_sprinkle(size_t id, Vector2 position){
        build_tex(id, position);
    }
    void ecs_entities::build_tex(size_t id, Vector2 position){
        auto tail_width = entity_config::mack_tail_frame.x;
        auto body_width = entity_config::mack_body_frame.x;
        auto head_width = entity_config::mack_head_frame.x;

        auto head_left = sprite_builders::build_dog_part_sprite(textures::mack_head_left, entity_config::mack_head_left_path, entity_config::mack_head_frame, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::mack_body_left, entity_config::mack_body_left_path, entity_config::mack_body_frame, {head_width, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::mack_tail_left, entity_config::mack_tail_left_path, entity_config::mack_tail_frame, {head_width + body_width, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::mack_tail_right, entity_config::mack_tail_right_path, entity_config::mack_tail_frame, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::mack_body_right, entity_config::mack_body_right_path, entity_config::mack_body_frame, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::mack_head_right, entity_config::mack_head_right_path, entity_config::mack_head_frame, {tail_width + body_width, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_customer_dog(id, position, sprites,
            hitbox_builders::build_dog_across_hitbox(position));
    }
    void ecs_entities::build_zadie(size_t id, Vector2 position){
        build_tex(id, position);
    }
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

    void ecs_entities::build_belle(size_t id, Vector2 position){
        build_gianluca(id, position);
    }
    void ecs_entities::build_boris(size_t id, Vector2 position){
        build_gianluca(id, position);
    }
    void ecs_entities::build_gianluca(size_t id, Vector2 position){
        auto tail_width = entity_config::gianluca_tail_frame.x;
        auto body_width = entity_config::gianluca_body_frame.x;
        auto head_width = entity_config::gianluca_head_frame.x - 5;

        auto head_left = sprite_builders::build_dog_part_sprite(textures::gianluca_head_left, entity_config::gianluca_head_left_path, entity_config::gianluca_head_frame, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::gianluca_body_left, entity_config::gianluca_body_left_path, entity_config::gianluca_body_frame, {head_width, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::gianluca_tail_left, entity_config::gianluca_tail_left_path, entity_config::gianluca_tail_frame, {head_width + body_width, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::gianluca_tail_right, entity_config::gianluca_tail_right_path, entity_config::gianluca_tail_frame, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::gianluca_body_right, entity_config::gianluca_body_right_path, entity_config::gianluca_body_frame, {tail_width, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::gianluca_head_right, entity_config::gianluca_head_right_path, entity_config::gianluca_head_frame, {tail_width + body_width, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_waiter_dog(id, position, sprites, hitbox_builders::build_gianluca_hitbox(position));
    }
    void ecs_entities::build_gianmarco(size_t id, Vector2 position){
        build_gianluca(id, position);
    }
    void ecs_entities::build_lionel(size_t id, Vector2 position){
        auto tail_width = entity_config::lionel_tail_frame.x;
        auto body_width = entity_config::lionel_body_frame.x;
        auto head_width = entity_config::lionel_head_frame.x;

        auto head_left = sprite_builders::build_dog_part_sprite(textures::lionel_head_left, entity_config::lionel_head_left_path, entity_config::lionel_head_frame, Vector2Zero());
        auto body_left = sprite_builders::build_dog_part_sprite(textures::lionel_body_left, entity_config::lionel_body_left_path, entity_config::lionel_body_frame, {head_width - 21, 0});
        auto tail_left = sprite_builders::build_dog_part_sprite(textures::lionel_tail_left, entity_config::lionel_tail_left_path, entity_config::lionel_tail_frame, {head_width - 21 + body_width - 3, 0});

        auto tail_right = sprite_builders::build_dog_part_sprite(textures::lionel_tail_right, entity_config::lionel_tail_right_path, entity_config::lionel_tail_frame, Vector2Zero());
        auto body_right = sprite_builders::build_dog_part_sprite(textures::lionel_body_right, entity_config::lionel_body_right_path, entity_config::lionel_body_frame, {tail_width - 3, 0});
        auto head_right = sprite_builders::build_dog_part_sprite(textures::lionel_head_right, entity_config::lionel_head_right_path, entity_config::lionel_head_frame, {tail_width + body_width -21, 0});

        std::vector<std::vector<sprite::sprite>> sprites = {
            {tail_left, tail_right},
            {body_left, body_right},
            {head_left, head_right}
        };
        build_waiter_dog(id, position, sprites, hitbox_builders::build_lionel_hitbox(position));
    }
    void ecs_entities::build_maxine(size_t id, Vector2 position){
        build_gianluca(id, position);
    }
    void ecs_entities::build_rox(size_t id, Vector2 position){
        build_gianluca(id, position);
    }
    void ecs_entities::build_ruby(size_t id, Vector2 position){
        build_gianluca(id, position);
    }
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
    sprite::sprite decoration_sprite, hitbox::hitbox decoration_hitbox, size_t decoration_id){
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
    
    component_helpers::add_entity_item_component(id, items::item_ref(entity_config::decoration_category, decoration_id));
}
    void ecs_entities::build_test_decoration(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_test_decoration_sprite(entity_config::test_decoration_frame),
            hitbox_builders::build_test_decoration_hitbox(position), entity_config::test_decoration);
    }
    void ecs_entities::build_bone_temple(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_bone_temple(), hitbox_builders::build_bone_temple_hitbox(position), entity_config::bone_temple);
    }
    void ecs_entities::build_bottlebrush_tree(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_bottlebrush_tree(), hitbox_builders::build_bottlebrush_tree_hitbox(position), entity_config::bottlebrush_tree);
    }
    void ecs_entities::build_brother_may_i_have_some_oats(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_brother_may_i_have_some_oats(), 
        hitbox_builders::build_brother_may_i_have_some_oats_hitbox(position), entity_config::brother_may_i_have_some_oats);
    }
    void ecs_entities::build_cherry_tomatoes(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_cherry_tomatoes(), hitbox_builders::build_cherry_tomatoes_hitbox(position), entity_config::cherry_tomatoes);
    }
    void ecs_entities::build_conversation_pit(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_conversation_pit(), hitbox_builders::build_conversation_pit_hitbox(position), entity_config::conversation_pit);
    }
    void ecs_entities::build_daft_pug(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_daft_pug(), hitbox_builders::build_daft_pug_hitbox(position), entity_config::daft_pug);

    }
    void ecs_entities::build_dog_balloons(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_dog_balloons(), hitbox_builders::build_dog_balloons_hitbox(position), entity_config::dog_balloons);

    }
    void ecs_entities::build_dog_painting(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_dog_painting(), hitbox_builders::build_dog_painting_hitbox(position), entity_config::dog_painting);
    }
    void ecs_entities::build_doggie_bags(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_doggie_bags(), hitbox_builders::build_doggie_bags_hitbox(position), entity_config::doggie_bags);

    }
    void ecs_entities::build_eldritch_mushrooms(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_eldritch_mushrooms(), hitbox_builders::build_eldritch_mushrooms_hitbox(position), entity_config::eldritch_mushrooms);

    }
    void ecs_entities::build_ficus_lytra(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_ficus_lytra(), hitbox_builders::build_ficus_lytra_hitbox(position), entity_config::ficus_lytra);

    }
    void ecs_entities::build_fire_hydrant_a(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_fire_hydrant_a(), hitbox_builders::build_fire_hydrant_a_hitbox(position), entity_config::fire_hydrant_a);

    }
    void ecs_entities::build_fire_hydrant_b(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_fire_hydrant_b(), hitbox_builders::build_fire_hydrant_b_hitbox(position), entity_config::fire_hydrant_b);

    }
    void ecs_entities::build_fire_hyrandt_c(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_fire_hydrant_c(), hitbox_builders::build_fire_hydrant_c_hitbox(position), entity_config::fire_hyrandt_c);

    }
    void ecs_entities::build_frangipani(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_frangipani(), hitbox_builders::build_frangipani_hitbox(position), entity_config::frangipani);

    }
    void ecs_entities::build_galahs(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_galahs(), hitbox_builders::build_galahs_hitbox(position), entity_config::galahs);

    }
    void ecs_entities::build_gargoyle(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_gargoyle(), hitbox_builders::build_gargoyle_hitbox(position), entity_config::gargoyle);
    }
    void ecs_entities::build_george_arr_arr_martin(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_george_arr_arr_martin(), hitbox_builders::build_george_arr_arr_martin_hitbox(position), entity_config::george_arr_arr_martin);
    }
    void ecs_entities::build_husky_choir(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_husky_choir(), hitbox_builders::build_husky_choir_hitbox(position), entity_config::husky_choir);
    }
    void ecs_entities::build_koi_pond(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_koi_pond(), hitbox_builders::build_koi_pond_hitbox(position), entity_config::koi_pond);
    }
    void ecs_entities::build_lady_and_the_tramp(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_lady_and_the_tramp(), hitbox_builders::build_lady_and_the_tramp_hitbox(position), entity_config::lady_and_the_tramp);
    }

    void ecs_entities::build_le_poisson_steve(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_le_poisson_steve(), hitbox_builders::build_le_poisson_steve_hitbox(position), entity_config::le_poisson_steve);
    }
    void ecs_entities::build_monsterra(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_monsterra(), hitbox_builders::build_monsterra_hitbox(position), entity_config::monsterra);
    }
    void ecs_entities::build_pavlov(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_pavlov(), hitbox_builders::build_pavlov_hitbox(position), entity_config::pavlov);
    }
    void ecs_entities::build_pisa_dogs(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_pisa_dogs(), hitbox_builders::build_pisa_dogs_hitbox(position), entity_config::pisa_dogs);
    }
    void ecs_entities::build_poker_table(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_poker_table(), hitbox_builders::build_poker_table_hitbox(position), entity_config::poker_table);
    }
    void ecs_entities::build_polish_cow(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_polish_cow(), hitbox_builders::build_polish_cow_hitbox(position), entity_config::polish_cow);
    }
    void ecs_entities::build_remy_skating(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_remy_skating(), hitbox_builders::build_remy_skating_hitbox(position), entity_config::remy_skating);
    }
    void ecs_entities::build_straw_cerberus(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_straw_cerberus(), hitbox_builders::build_straw_cerberus_hitbox(position), entity_config::straw_cerberus);
    }
    void ecs_entities::build_the_bone_throne(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_the_bone_throne(), hitbox_builders::build_the_bone_throne_hitbox(position), entity_config::the_bone_throne);
    }
    void ecs_entities::build_the_pawdcast(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_the_pawdcast(), hitbox_builders::build_the_pawdcast_hitbox(position), entity_config::the_pawdcast);
    }
    void ecs_entities::build_thinking_cat_statue(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_thinking_cat_statue(), hitbox_builders::build_thinking_cat_statue_hitbox(position), entity_config::thinking_cat_statue);
    }
    void ecs_entities::build_this_is_fine_dog(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_this_is_fine_dog(), hitbox_builders::build_this_is_fine_dog_hitbox(position), entity_config::this_is_fine_dog);
    }
    void ecs_entities::build_tony_and_joe(size_t id, Vector2 position){
        build_decoration(id, position, sprite_builders::build_tony_and_joe(), hitbox_builders::build_tony_and_joe_hitbox(position), entity_config::tony_and_joe);
    }
    // TODO move this function, wtf is it doing here 
void ecs_entities::build_hud_root(size_t id, Vector2 position, sprite::nine_sprite& panel){
    component_helpers::add_entity_positional_component(id, position);
    component_helpers::add_hud_component(id, panel);
}

void ecs_entities::build_station(size_t id, Vector2 position,
    sprite::sprite station_sprite, hitbox::hitbox station_hitbox,
    float station_reach, std::array<std::optional<Vector2>, DIRECTIONS> offsets, std::vector<size_t> interactable_interactions){
    build_decoration(id, position, station_sprite, station_hitbox, entity_config::test_decoration);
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
    void ecs_entities::build_counter(size_t id, Vector2 position, sprite::sprite sprite, hitbox::hitbox counter_hitbox){
        build_station(id, position,
            sprite,
            counter_hitbox,
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt}, interaction_config::counter_interactee);
        
        // TODO 22/12 define a storage position offset for the counter and apply it based on the counter width and height
        // TODO pending config changes
        auto storage_position = Vector2Add(position, Vector2{level_config::edge_weight * 0.4f, level_config::edge_weight * 0.25f});
        component_helpers::add_entity_food_storage_component(id, entity_config::counter_storage_capcity, storage_position);

        // here build the hud text component for it. the overaching hud component should already exist 
        
    }
        void ecs_entities::build_steel_food_counter(size_t id, Vector2 position){
            build_counter(id, position, sprite_builders::build_steel_food_counter_sprite(), hitbox_builders::build_steel_food_counter_hitbox(position));
        }
        void ecs_entities::build_wooden_food_counter(size_t id, Vector2 position){
            build_counter(id, position, sprite_builders::build_wooden_food_counter_sprite(), hitbox_builders::build_food_counter_hitbox(position));
        }
    void ecs_entities::build_table(size_t id, Vector2 position, sprite::sprite sprite, hitbox::hitbox table_hitbox){
        build_station(id, position,
            sprite,
            table_hitbox,
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right,
             std::nullopt, std::nullopt}, interaction_config::table_interactee);
            // for issue 123, pending counter work
            auto storage_position = Vector2Add(position, Vector2{level_config::edge_weight * 0.4f, level_config::edge_weight * 0.25f});
            component_helpers::add_entity_food_storage_component(id, 1 , storage_position);
    }
        void ecs_entities::build_dining_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_dining_table_sprite(), hitbox_builders::build_table_hitbox(position));
        }
        void ecs_entities::build_schmoov_brown_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_schmoov_brown_table_sprite(), hitbox_builders::build_schmoov_brown_table_hitbox(position));
        }
        void ecs_entities::build_schmoov_cream_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_schmoov_cream_table_sprite(), hitbox_builders::build_schmoov_cream_table_hitbox(position));
        }
        void ecs_entities::build_schmoov_green_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_schmoov_green_table_sprite(), hitbox_builders::build_schmoov_green_table_hitbox(position));
        }
        void ecs_entities::build_schmoov_pink_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_schmoov_pink_table_sprite(), hitbox_builders::build_schmoov_pink_table_hitbox(position));
        }
        void ecs_entities::build_schmoov_red_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_schmoov_red_table_sprite(), hitbox_builders::build_schmoov_red_table_hitbox(position));
        }
        void ecs_entities::build_schmoov_yellow_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_schmoov_yellow_table_sprite(), hitbox_builders::build_schmoov_yellow_table_hitbox(position));
        }
        void ecs_entities::build_test_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_test_table(), hitbox_builders::build_table_hitbox(position));
        }
        void ecs_entities::build_tiled_table(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_sprite(), hitbox_builders::build_table_hitbox(position));
        }
        void ecs_entities::build_tiled_table_blue(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_blue_sprite(), hitbox_builders::build_table_hitbox(position));
        }
        void ecs_entities::build_tiled_table_green(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_green_sprite(), hitbox_builders::build_table_hitbox(position));
        }
        void ecs_entities::build_tiled_table_orange(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_orange_sprite(), hitbox_builders::build_table_hitbox(position));
        }
        void ecs_entities::build_tiled_table_red(size_t id, Vector2 position){
            build_table(id, position, sprite_builders::build_tiled_table_red_sprite(), hitbox_builders::build_table_hitbox(position));
        }
        
    void ecs_entities::build_dishwasher(size_t id, Vector2 position){
        build_station(id, position,
            sprite_builders::build_dishwasher_sprite(),
            hitbox_builders::build_dishwasher_hitbox(position),
            entity_config::station_reach,
            {entity_config::station_slot_left, entity_config::station_slot_right, std::nullopt, std::nullopt});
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
        void ecs_entities::build_oven(size_t id, Vector2 position){
            build_cooking_station(id, position,
                sprite_builders::build_oven_sprite(),
                hitbox_builders::build_oven_hitbox(position),
                entity_config::station_reach,
                {entity_config::station_slot_left, entity_config::station_slot_right,
                    std::nullopt, std::nullopt},
                    recipe_builders::build_recipes(recipe_config::oven_recipes));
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
    /**
        // void build_stove();
    */

void ecs_entities::build_food(size_t id, Vector2 position, sprite::sprite food_sprite){
    component_helpers::add_entity_positional_component(id, position);

    std::vector<sprite::sprite> sprites = {food_sprite};
    std::vector<components::renderable_component::sprite_part> bodies = {
        component_builders::build_entity_sprite_part(sprites, 0)};
    component_helpers::add_entity_renderable_component(id, bodies);
    component_helpers::add_entity_state_machine_component(id, state_machine_builders::build_food_state_machine());
    
}
void ecs_entities::build_bird(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_bird_sprite());
    component_helpers::add_entity_food_component(id, entity_config::bird);
}
void ecs_entities::build_blueberries(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_blueberries_sprite());
    component_helpers::add_entity_food_component(id, entity_config::blueberries);
}
void ecs_entities::build_bone_biscuits(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_bone_biscuits_sprite());
    component_helpers::add_entity_food_component(id, entity_config::bone_biscuits);
}
void ecs_entities::build_bucket_of_pizzels(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_bucket_of_pizzels_sprite());
    component_helpers::add_entity_food_component(id, entity_config::bucket_of_pizzels);
}
void ecs_entities::build_bunnings_snag(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_bunnings_snag_sprite());
    component_helpers::add_entity_food_component(id, entity_config::bunnings_snag);
}
void ecs_entities::build_butter(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_butter_sprite());
    component_helpers::add_entity_food_component(id, entity_config::butter);
}
void ecs_entities::build_carbonara(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_carbonara_sprite());
    component_helpers::add_entity_food_component(id, entity_config::carbonara);
}
void ecs_entities::build_charpoocherie_board(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_charpoocherie_board_sprite());
    component_helpers::add_entity_food_component(id, entity_config::charpoocherie_board);
}
void ecs_entities::build_cutlets(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_cutlets_sprite());
    component_helpers::add_entity_food_component(id, entity_config::cutlets);
}
void ecs_entities::build_escargot(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_lasagna_sprite());
    component_helpers::add_entity_food_component(id, entity_config::escargot);
}
void ecs_entities::build_espresso(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_espresso_sprite());
    component_helpers::add_entity_food_component(id, entity_config::espresso);
}
void ecs_entities::build_fish_and_a_ricecake(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_fish_and_a_ricecake_sprite());
    component_helpers::add_entity_food_component(id, entity_config::fish_and_a_ricecake);
}
void ecs_entities::build_haianese_chicken(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_haianese_chicken_sprite());
    component_helpers::add_entity_food_component(id, entity_config::haianese_chicken);
}
void ecs_entities::build_lasagna(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_lasagna_sprite());
    component_helpers::add_entity_food_component(id, entity_config::lasagna);
}
void ecs_entities::build_lemongrass(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_lemongrass_sprite());
    component_helpers::add_entity_food_component(id, entity_config::lemongrass);
}
void ecs_entities::build_pandoro(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_pandoro_sprite());
    component_helpers::add_entity_food_component(id, entity_config::pandoro);
}
void ecs_entities::build_pork_knuckles(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_pork_knuckles_sprite());
    component_helpers::add_entity_food_component(id, entity_config::pork_knuckles);
}
void ecs_entities::build_prozac(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_prozac_sprite());
    component_helpers::add_entity_food_component(id, entity_config::prozac);
}
void ecs_entities::build_pup_cup(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_pup_cup_sprite());
    component_helpers::add_entity_food_component(id, entity_config::pup_cup);
}
void ecs_entities::build_puppardelle_ragu(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_puppardelle_ragu_sprite());
    component_helpers::add_entity_food_component(id, entity_config::puppardelle_ragu);
}
void ecs_entities::build_risotto(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_risotto_sprite());
    component_helpers::add_entity_food_component(id, entity_config::risotto);
}
void ecs_entities::build_sandvich(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_sandvich_sprite());
    component_helpers::add_entity_food_component(id, entity_config::sandvich);
}
void ecs_entities::build_sausage_on_a_stick(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_sausage_on_a_stick_sprite());
    component_helpers::add_entity_food_component(id, entity_config::sausage_on_a_stick);
}
void ecs_entities::build_shishamo(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_shishamo_sprite());
    component_helpers::add_entity_food_component(id, entity_config::shishamo);
}
void ecs_entities::build_tiger_pie(size_t id, Vector2 position){
    build_food(id, position, sprite_builders::build_tiger_pie_sprite());
    component_helpers::add_entity_food_component(id, entity_config::tiger_pie);
}

// position and renderable only - no hitbox, so it is never in the spatial index
// and is_entity_in_frame never culls it
void ecs_entities::build_background(size_t id){
    component_helpers::add_entity_positional_component(id, Vector2{0.0f, 0.0f});
    std::vector<sprite::sprite> sprites = {sprite_builders::build_background_sprite()};
    
    std::vector<components::renderable_component::sprite_part> bodies = {component_builders::build_entity_sprite_part(sprites, 0)};
    component_helpers::add_entity_renderable_component(id, bodies);
}
