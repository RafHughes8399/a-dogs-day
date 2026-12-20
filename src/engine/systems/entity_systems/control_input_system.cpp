#include "component.h"
#include "component_managers.hpp"
#include "config/config.h"
#include "debug_log_interface.h"
#include "debug_logger.h"
#include "decoration_events.h"
#include "entity_events.h"
#include "entity_systems.hpp"
#include "events_interface.h"
#include "input_events.h"
#include "interface_systems/interface_systems.hpp"
#include "menus.h"
#include "raglib.h"
#include "system.h"
#include "system_events.h"
#include "testing_helpers.hpp"
#include <cmath>
#include <cstddef>
#include <memory>
#include <optional>
#include <raylib.h>
#include <raymath.h>

namespace {
    bool is_interactable(size_t entity_id){
        return component_managers::entity_interactable_manager_.get_component(entity_id) != nullptr;
    }
    Vector2 snapped_to_grid(Vector2 position){
        auto edge = level_config::edge_weight;
        return Vector2{std::round(position.x / edge) * edge, std::round(position.y / edge) * edge};
    }
}

void systems::control_input_system::on_cursor_created(const events::cursor_created& event){
    cursor_id_ = static_cast<int>(event.get_id());
    debug::log("[control_input_system::on_cursor_created] cursor id: " + std::to_string(cursor_id_));
}

void systems::control_input_system::on_item_from_inventory(const events::item_from_inventory& event){
    items::item_ref ref{event.get_category(), event.get_item_id()};
    if(not items::item_encyclopedia::get_instance().has_definition(ref)){ return; }
    control_state_ = game_config::placing_from_inventory;
    debug::log("[control_input_system::on_item_from_inventory] control state: placing_from_inventory");
}

// ---------------- input dispatch ----------------
void systems::control_input_system::check_inputs(size_t id, std::vector<game_config::input>& controls, float delta){
    for(auto it = controls.begin(); it != controls.end(); ++it){
        auto input = (*it).key_;
        auto action = (*it).action_;
        switch (action) {
            case game_config::key_press:
                if(IsKeyPressed(input)){
                    // perfform the control that the manager has at the key's index
                    dispatch(input, action, id, delta);
                }
                break;
            case game_config::key_hold:
                if(IsKeyDown(input)){
                    dispatch(input, action, id, delta);
                }
                break;
            case game_config::mouse_press:
                if(IsMouseButtonPressed(input)){
                    dispatch(input, action, id, delta);
                }
            break;
            case game_config::mouse_hold:
                if(IsMouseButtonDown(input)){
                    dispatch(input, action, id, delta);
                }
                break;
            case game_config::mouse_released:
                if(IsMouseButtonReleased(input)){
                    dispatch(input, action, id, delta);
                }
                break;
            case game_config::mouse_up:
                if(IsMouseButtonUp(input)){
                    dispatch(input, action, id, delta);
                }
                break;
        }
    }
}
// TODO (15 / 10 / 26) zoom disabled - update no longer calls this. the hud is drawn at a fixed
// screen size but its hitboxes are world space, so any zoom other than 1 splits them apart
void systems::control_input_system::check_mouse_scroll(float time_delta){
    if(not Vector2Equals(GetMouseWheelMoveV(), Vector2Zero())){
        mouse_scroll(GetMouseWheelMoveV(), time_delta);
    }
}

// an entity can hold a binding this system has no action for - that is a scheme
// that has not been built yet, not an error
void systems::control_input_system::dispatch(int key, int action, size_t id, float delta){
    auto& map = control_function_maps_[control_state_];
    auto control = map.find({key, action});
    if(control == map.end()){ return; }
    control->second(id, delta);
}

void systems::control_input_system::update(float delta){
    // * check key components
    for(auto it = component_managers::entity_control_manager_.begin(); it != component_managers::entity_control_manager_.end(); ++it){
        size_t id = static_cast<size_t>(*&it->first);
        auto inputs = it->second.get_inputs();
        check_inputs(id, inputs, delta);
    }
    // * check mouse components
    for(auto it = component_managers::entity_mouse_input_manager_.begin(); it != component_managers::entity_mouse_input_manager_.end(); ++it){
        size_t id = static_cast<size_t>(*&it->first);
        auto inputs = it->second.get_inputs();
        auto cursor_position = rendering_system::get_instance().screen_to_world(GetMousePosition());
        auto* position = component_managers::entity_positional_manager_.get_component(id);
        if(position != nullptr and not Vector2Equals(position->get_position(), cursor_position)){
            systems::movement_system::get_instance().update_position(id, cursor_position);
            // emit a cursor moved event that the hud spatial system listenes to
                events::cursor_moved moved = {id, cursor_position};
                event_interface::execute_event(moved);
        }
        // * check for mouse input also
        check_inputs(id, inputs, delta);
    }
    // * and check for scroll inputs
    // check_mouse_scroll(delta);
}

// ------------------------------- control map ------------------------------- //

// ---------------- control map ----------------
// * the ECS twin of player::controls::build_default_controls_state - same
// * bindings, same calls. it is one map rather than the three parallel ones the
// * player keeps because the {key_, action_} key already says which of press /
// * hold / mouse a binding is.
// * TODO (25 / 8 / 26) no editing scheme yet. the player swapped schemes by indexing a second
// * map; here which bindings an entity has is the entity's own data, so a scheme
// * swap means swapping the component's bindings. edit_mode / exit_edit stay
// * unbound until that is settled.
void systems::control_input_system::build_control_map(){
    auto& base = control_function_maps_[game_config::default_controls];
    base[{game_config::key_press_actions::dog_switch, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; switch_dog();};
    base[{game_config::key_press_actions::shop_open, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; open_shop();};
    base[{game_config::key_press_actions::inventory_open, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; open_inventory();};
    base[{game_config::key_press_actions::menu_open, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; open_menu();};
    base[{game_config::key_press_actions::quests_open, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; open_quests();};
    base[{game_config::key_press_actions::map_open, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; open_map();};
    base[{game_config::key_press_actions::back, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; back();};
    base[{game_config::key_press_actions::debug_toggle, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; toggle_debug_logger();};

    // the four game_config::player_controls binds
    base[{game_config::key_hold_actions::move_up, game_config::key_hold}] =
        [this](size_t id, float delta) -> void {(void) id;
            move_view_frame(level_config::direction_scalars[level_config::directions::up], delta);};
    base[{game_config::key_hold_actions::move_down, game_config::key_hold}] =
        [this](size_t id, float delta) -> void {(void) id;
            move_view_frame(level_config::direction_scalars[level_config::directions::down], delta);};
    base[{game_config::key_hold_actions::move_left, game_config::key_hold}] =
        [this](size_t id, float delta) -> void {(void) id;
            move_view_frame(level_config::direction_scalars[level_config::directions::left], delta);};
    base[{game_config::key_hold_actions::move_right, game_config::key_hold}] =
        [this](size_t id, float delta) -> void {(void) id;
            move_view_frame(level_config::direction_scalars[level_config::directions::right], delta);};

    // the two game_config::cursor_controls binds
    base[{MOUSE_BUTTON_LEFT, game_config::mouse_press}] =
        [this](size_t id, float delta) -> void {(void) delta; left_click(id);};
    base[{MOUSE_BUTTON_RIGHT, game_config::mouse_press}] =
        [this](size_t id, float delta) -> void {(void) delta; right_click(id);};

    auto& placing = control_function_maps_[game_config::placing_from_inventory];
    placing[{MOUSE_BUTTON_LEFT, game_config::mouse_press}] =
        [this](size_t id, float delta) -> void {(void) delta; placing_from_inventory_left_click(id);};
    placing[{game_config::key_press_actions::back, game_config::key_press}] =
        [this](size_t id, float delta) -> void {(void) id; (void) delta; placing_from_inventory_back();};
    for(auto direction : {game_config::key_hold_actions::move_up, game_config::key_hold_actions::move_down,
        game_config::key_hold_actions::move_left, game_config::key_hold_actions::move_right}){
        placing[{direction, game_config::key_hold}] = base[{direction, game_config::key_hold}];
    }
}

// ------------------------------- the actions ------------------------------- //

// ---------------- actions ----------------
// the menu-opening actions differ only by which action they announce
void systems::control_input_system::queue_key_press(int key){
    std::unique_ptr<events::event> key_press = std::make_unique<events::key_press>(key);
    event_interface::queue_event(key_press);
}

void systems::control_input_system::back(){
    queue_key_press(game_config::key_press_actions::back);
}
void systems::control_input_system::placing_from_inventory_left_click(size_t id){
    auto* carrier = component_managers::entity_carrier_manager_.get_component(id);
    if(not carrier or not carrier->is_carrying()){ return; }
    auto carried = *carrier->get_carried_entity();
    auto* carried_position = component_managers::entity_positional_manager_.get_component(carried);
    if(carried_position == nullptr){ return; }
    movement_system::get_instance().update_position(carried, snapped_to_grid(carried_position->get_position()));
    if(not spatial_system::get_instance().can_place_entity(carried, id, GetMousePosition())){ return; }
    carrier->drop();
    control_state_ = game_config::default_controls;
    queue_key_press(game_config::key_press_actions::inventory_open);
    
}
void systems::control_input_system::placing_from_inventory_back(){
    auto* carrier = cursor_id_ == game_config::empty_entity ? nullptr
        : component_managers::entity_carrier_manager_.get_component(static_cast<size_t>(cursor_id_));
    if(carrier != nullptr and carrier->is_carrying()){
        auto carried = *carrier->get_carried_entity();
        auto* item = component_managers::entity_item_manager_.get_component(carried);
        if(item != nullptr){
            auto ref = item->get_ref();
            std::unique_ptr<events::event> store_item = std::make_unique<events::store_item>(
                ref.get_category(), ref.get_id());
            event_interface::queue_event(store_item);
            if(ref.get_category() == entity_config::station_category){
                entity_lifespan_system::get_instance().destroy_station(carried);
            }
            else{
                entity_lifespan_system::get_instance().destroy_decoration(carried);
            }
        }
        else{
            entity_lifespan_system::get_instance().destroy_decoration(carried);
        }
        carrier->drop();
    }
    control_state_ = game_config::default_controls;
    menu_navigation_system::get_instance().show(menus::inventory);
    //queue_key_press(game_config::key_press_actions::inventory_open);
}
void systems::control_input_system::open_inventory(){
    queue_key_press(game_config::key_press_actions::inventory_open);
}
void systems::control_input_system::open_map(){
    queue_key_press(game_config::key_press_actions::map_open);
}
void systems::control_input_system::open_menu(){
    queue_key_press(game_config::key_press_actions::menu_open);
}
void systems::control_input_system::open_quests(){
    queue_key_press(game_config::key_press_actions::quests_open);
}
void systems::control_input_system::open_shop(){
    queue_key_press(game_config::key_press_actions::shop_open);
}
void systems::control_input_system::toggle_debug_logger(){
    debug::logger::get_instance().toggle();
}

void systems::control_input_system::select_dog(){
    std::unique_ptr<events::event> select_dog_event = std::make_unique<events::selected_dog>(selected_dog_);
    event_interface::queue_event(select_dog_event);
}
void systems::control_input_system::switch_dog(){
    selected_dog_ ^= 1; // flip the dog id
    select_dog();
}

void systems::control_input_system::move_view_frame(Vector2 direction_scalar, float){
    auto move_vector = Vector2Scale(direction_scalar, camera_config::camera_move_speed);
    rendering_system::get_instance().move_camera(move_vector);
}


void systems::control_input_system::left_click(size_t id){
    auto* cursor = component_managers::entity_positional_manager_.get_component(id);
    if(cursor == nullptr){ return; }
    auto click_position = cursor->get_position();
    debug::log("[control_input_system::left_click, clicked] asked by: "
        + std::to_string(id)
        + ", position: " + raglib::vector_to_string(click_position));
    if(hud_systems::click_system::get_instance().click(click_position)){ return; }


    // check if carrying and attempt to drop the carreid entity,
    auto cursor_carrier = component_managers::entity_carrier_manager_.get_component(id);
    if(cursor_carrier and cursor_carrier->is_carrying()){
        auto carried_entity = cursor_carrier->get_carried_entity().value();
        auto* carried_position = component_managers::entity_positional_manager_.get_component(carried_entity);
        if(carried_position != nullptr){
            systems::movement_system::get_instance().update_position(carried_entity, snapped_to_grid(carried_position->get_position()));
        }
        if(systems::spatial_system::get_instance().can_place_entity(carried_entity,  id, GetMousePosition())){
            cursor_carrier->drop();
            std::unique_ptr<events::event> placed_down = std::make_unique<events::placed_down_decoration>(carried_entity);
            event_interface::execute_event(*placed_down);
        }
    }else{
        // otherwise check for selcting
        int entity_id = spatial_system::get_instance().check_collision_with(id, click_position);
        if(entity_id == game_config::empty_entity){
            debug::log("[control_input_system::left_click, hit nothing] deselecting, was: "
                + std::to_string(selection_system::get_instance().selected()));
                selection_system::get_instance().deselect();
                return;
        }
        else{
                debug::log("[control_input_system::left_click, hit entity] selecting: "
                    + std::to_string(entity_id));
                    selection_system::get_instance().select(static_cast<size_t>(entity_id));
                    debug::log("[control_input_system::left_click, selection settled] selected: "
                        + std::to_string(selection_system::get_instance().selected()));
        }
    }
}
// * right click tells the selected player dog entity where to go 
// ? maybe extendable to waiters too ? if i wanted to change how the waiter interaction stuff goes
// ! not sure where this should go right now. i think maybe a type system ? ceebs to implement that right now though
void systems::control_input_system::right_click(size_t id){
    auto* cursor = component_managers::entity_positional_manager_.get_component(id);
    if(cursor == nullptr){ return; }
    auto click_position = cursor->get_position();
    debug::log("[control_input_system::right_click, clicked] asked by: "
        + std::to_string(id)
        + ", position: " + raglib::vector_to_string(click_position));
    if(hud_systems::click_system::get_instance().click(click_position)){ return; }

    int selected = selection_system::get_instance().selected();
    if(selected == game_config::empty_entity){
        debug::log("[control_input_system::right_click, nothing selected] no path requested");
        return;
    }
    auto selected_id = static_cast<size_t>(selected);
    auto* selectable = component_managers::entity_selectable_manager_.get_component(selected_id);
    if(not helpers::is_dog(selectable->get_kind())){
        debug::log("[control_input_system::right_click, selection is not a player dog] id: "
            + std::to_string(selected_id)
            + ", kind: " + std::to_string(selectable->get_kind())
            + ", player dog kind: " + std::to_string(entity_config::player_dog_kind)
            + ", waiter dog kind: " + std::to_string(entity_config::waiter_dog_kind));
        return;
    }

    int entity_id = spatial_system::get_instance().check_collision_with(id, click_position,
        is_interactable);
    debug::log("[control_input_system::right_click, resolved destination] entity: "
        + (entity_id == game_config::empty_entity ? std::string("none, bare position")
                                                   : std::to_string(entity_id)));
        // * there is potential future to refactor this section. we know the type of the selectabl, or can differentiate at least 
        // * by selectable kind and that kind is an enum

        // * hence we could define an array of dog_click_behaviours
    std::unique_ptr<events::event> create_path_event;
    if(entity_id == game_config::empty_entity){
        create_path_event = std::make_unique<events::create_path_to>(selected_id, click_position, path::replace);
    }
    else{
        create_path_event = std::make_unique<events::create_path_to_entity>(
            selected_id, static_cast<size_t>(entity_id), path::replace);
    }
    event_interface::queue_event(create_path_event);
    debug::log("[control_input_system::right_click, queued path request] dog: "
        + std::to_string(selected_id)
        + ", destination: " + raglib::vector_to_string(click_position));
}

// TODO (15 / 10 / 26) zoom disabled - unreachable while check_mouse_scroll is out of update
void systems::control_input_system::mouse_scroll(Vector2 scroll_delta, float time_delta){
    // you actually dont need to know scroll delta, you do for y for direction
    (void) time_delta;
    rendering_system::get_instance().adjust_zoom(scroll_delta.y * camera_config::camera_zoom_speed);
}