#include "component.h"
#include "component_managers.hpp"
#include "component_helpers.hpp"
#include "config/game_config.h"
#include "debug_log_interface.h"
#include "entity_events.h"
#include "entity_systems.hpp"
#include "events_interface.h"
#include "hitbox.h"
#include "raglib.h"
#include "system.h"
#include <algorithm>
#include <raylib.h>
void systems::movement_system::on_cancel_paths_to(const events::cancel_paths_to& event){
    auto entity = event.get_id();
    cancel_paths_to(entity);
    
    // TODO issue 132 - figure out if the moving entity is a customer. then emit another event to reassign the customer
    // that would be listened by the relevant dbs
}
void systems::movement_system::on_create_path_to_entity_event(const events::create_path_to_entity& event){
    create_path_to_entity(event.get_id(), event.get_destination_entity(),
        event.get_checkpoints(), event.get_assignment());
}
void systems::movement_system::on_create_path_to_event(const events::create_path_to& event){
    create_path_to(event.get_id(), event.get_destination(), event.get_checkpoints(),
        event.get_assignment());
}

// ---------------- event handlers ----------------
void systems::movement_system::on_created_entity(const events::create_entity& event){
    size_t entity_id = event.get_id();
    if(component_helpers::is_mouse_positioned(entity_id)){ return; }
    if(auto* collision = component_managers::entity_collision_manager_.get_component(entity_id); collision != nullptr){
        auto box = collision->get_hitbox_component().get_hitbox().get_box();
        for(auto* graph : graphs()){
            graph->update_entity(box, static_cast<int>(entity_id));
        }
    }
}

void systems::movement_system::on_destroyed_entity(const events::remove_entity& event){
    if(component_helpers::is_mouse_positioned(event.get_id())){ return; }
    if(auto* collision = component_managers::entity_collision_manager_.get_component(event.get_id()); collision != nullptr){
        auto box = collision->get_hitbox_component().get_hitbox().get_box();
        for(auto* graph : graphs()){
            graph->remove_entity(box, static_cast<int>(event.get_id()));
        }
    }
}
void systems::movement_system::on_moved_entity(const events::move_entity& event){
    if(component_helpers::is_mouse_positioned(event.get_id())){ return; }
    for(auto* graph : graphs()){
        graph->remove_entity(event.get_pre_move(), static_cast<int>(event.get_id()));
        graph->update_entity(event.get_post_move(), static_cast<int>(event.get_id()));
    }
}

void systems::movement_system::on_picked_up_decoration_event(const events::picked_up_decoration& event){
    auto picked_up_entity = event.get_id();
    pause_paths_to(picked_up_entity);

}
void systems::movement_system::on_placed_down_decoration_event(const events::placed_down_decoration& event){
    auto placed_down_entity = event.get_id();
    recalculate_path_to(placed_down_entity);
}

// ---------------- frame update ----------------
void systems::movement_system::update(float delta){
    // here is where all the paths are checked [recalculated iff need be and movement occurs ]
    // i think the path recalculation is better done on a "movement entity discovers its path is blocked check" rather than a
    // decoration or some other entity is moved, as that would trigger possibly many unnecessary recalculations

    // definitely should recalc when the destination entity is moved though
    for(auto it = component_managers::entity_movement_manager_.begin(); it != component_managers::entity_movement_manager_.end(); ++it){
        size_t id = it->first;
        auto* movement = component_managers::entity_movement_manager_.get_component(id);
        auto* position = component_managers::entity_positional_manager_.get_component(id);
        if(movement == nullptr or position == nullptr){ continue; }
        if(movement->get_paths().empty()){ continue; }

        auto& current = movement->get_current_path();
        auto waypoint = current.get_next_position();
        if(current.is_paused()){continue;}
        if(movement->has_reached_position(position->get_position())){
            update_position(id, waypoint);
            current.advance();

            if(current.is_path_complete()){
                auto destination_entity = current.get_destination_entity();
                movement->finish_path();
                if(not movement->get_paths().empty()){
                    determine_direction(id, *movement, position->get_position(),
                        movement->get_current_path().get_next_position());
                }
                else{
                    std::unique_ptr<events::event> completed = std::make_unique<events::dog_completed_path>(
                        id, waypoint, destination_entity);
                    event_interface::queue_event(completed);
                }
                continue;
            }
            determine_direction(id, *movement, position->get_position(), current.get_next_position());
        }

        auto step = Vector2Scale(Vector2Multiply(movement->get_move_speed(),
            movement->get_direction_scalar()), delta);
        update_position(id, Vector2Add(position->get_position(), step));
    }
}
// ---------------- position writes ----------------
void systems::movement_system::update_position(size_t id, Vector2 new_position){
    auto* position = component_managers::entity_positional_manager_.get_component(id);
    if(position == nullptr){ return; }
    position->set_position(new_position);

    // the hitbox is the position stored a second time, so it moves in the same
    // write - every variant, so a later facing change lands somewhere correct
    Rectangle pre_move{};
    Rectangle post_move{};
    if(auto* collision = component_managers::entity_collision_manager_.get_component(id)){
        pre_move = collision->get_hitbox_component().get_hitbox().get_box();
        for(auto& box : collision->get_hitbox_component().get_hitboxes()){
            box.update(new_position);
        }
        post_move = collision->get_hitbox_component().get_hitbox().get_box();
    }

    // executed, not queued - the spatial index must not lag the position by a frame
    events::move_entity moved{id, pre_move, post_move};
    event_interface::execute_event(moved);
}

bool systems::movement_system::build_leg(Vector2 source, Vector2 direction, Vector2 destination,
    size_t target_entity, std::optional<size_t> destination_entity, std::vector<path::path>& legs){
    // * whichever graph holds both ends plans the leg. asking resolve_graph
    // * would not do - it always answers cafe for a position in the overlap
    // * band, so a leg leaving the band for the footpath could never be planned
    for(auto* candidate : graphs()){
        if(not candidate->position_in_area(source)){ continue; }
        if(not candidate->position_in_area(destination)){ continue; }
        auto leg = create_path(*candidate, source, direction, destination, target_entity, destination_entity);
        if(not leg.has_value()){ continue; }
        legs.push_back(std::move(leg.value()));
        return true;
    }
    debug::log("[movement_system::build_leg] no graph planned a leg from "
        + raglib::vector_to_string(source) + " to " + raglib::vector_to_string(destination));
    return false;
}

bool systems::movement_system::build_legs(Vector2 source, Vector2 direction, Vector2 destination,
    size_t target_entity, std::optional<size_t> destination_entity, const std::vector<Vector2>& checkpoints,
    std::vector<path::path>& legs){
    auto leg_source = source;
    for(auto checkpoint : checkpoints){
        if(not build_leg(leg_source, direction, checkpoint, target_entity, std::nullopt, legs)){
            debug::log("[movement_system::build_legs] checkpoint leg FAILED from "
                + raglib::vector_to_string(leg_source) + " to "
                + raglib::vector_to_string(checkpoint));
            return false;
        }
        leg_source = checkpoint;
    }
    // * only the leg left after the checkpoints run out carries the destination
    // * entity - it is what tells arrival which entity was reached, and a
    // * checkpoint reaches nothing
    return build_leg(leg_source, direction, destination, target_entity, destination_entity, legs);
}

// ---------------- graph resolver ----------------
graph::level_graph& systems::movement_system::resolve_graph(Vector2 position){
    return cafe_.position_in_area(position) ? cafe_ : footpath_;
}
std::array<graph::level_graph*, 2> systems::movement_system::graphs(){
    return {&cafe_, &footpath_};
}
std::optional<path::path> systems::movement_system::create_path(Vector2 source, Vector2 direction,
    Vector2 destination, size_t target_entity, std::optional<size_t> destination_entity){
    auto& source_graph = resolve_graph(source);
    if(not source_graph.position_in_area(source)){ return std::nullopt; }
    return create_path(source_graph, source, direction, destination, target_entity, destination_entity);
}

// ---------------- path features  -----------------
std::optional<path::path> systems::movement_system::create_path(graph::level_graph& graph,
    Vector2 source, Vector2 direction, Vector2 destination, size_t target_entity,
    std::optional<size_t> destination_entity){
    if(not graph.position_in_area(source)){
        debug::log("[movement_system::create_path] source outside this graph: "
            + raglib::vector_to_string(source));
        return std::nullopt;
    }
    if(not graph.position_in_area(destination)){
        debug::log("[movement_system::create_path] destination outside this graph: "
            + raglib::vector_to_string(destination));
        return std::nullopt;
    }
    auto positions = graph.find_path(source, destination, direction, target_entity, destination_entity);
    if(positions.empty()){
        debug::log("[movement_system::create_path] no route through this graph from "
            + raglib::vector_to_string(source) + " to " + raglib::vector_to_string(destination)
            + ", destination occupant: " + std::to_string(graph.occupant_at(destination)));
        return std::nullopt;
    }
    return path::build_path(source, destination, positions, destination_entity);
}
void systems::movement_system::cancel_paths_to(size_t destination_entity){
        for(auto& [target_entity, movement] : component_managers::entity_movement_manager_){
        if(movement.get_paths().empty()){ continue; }
        if(movement.get_paths().back().get_destination_entity() == destination_entity){ 
            movement.clear_paths();
            auto* position = component_managers::entity_positional_manager_.get_component(target_entity);
            if(position == nullptr){ continue; }
            std::unique_ptr<events::event> completed = std::make_unique<events::dog_completed_path>(
                target_entity, position->get_position());
            event_interface::queue_event(completed);
            // TODO this return stops at the first match - any other dog heading to the same entity keeps its path
            return;
         }
    }
}

void systems::movement_system::commit_route(size_t entity_id, components::movement_component& movement,
    components::position_component& position, path::assignment mode, std::vector<path::path> legs){
    // * the mode applies to the route, not to each leg - legs after the first
    // * always append, or each would wipe the one before it
    auto paths_before = movement.get_paths().size();
    if(mode == path::replace){ movement.clear_paths(); }
    const bool start_from_idle = movement.get_paths().empty();
    auto legs_committed = legs.size();
    for(auto& leg : legs){ movement.append_path(std::move(leg)); }
    debug::log("[movement_system::commit_route] dog: " + std::to_string(entity_id)
        + ", mode: " + std::string(mode == path::replace ? "replace" : "append")
        + ", paths before: " + std::to_string(paths_before)
        + ", cleared: " + std::string(mode == path::replace ? "yes" : "no")
        + ", legs committed: " + std::to_string(legs_committed)
        + ", paths after: " + std::to_string(movement.get_paths().size()));
    if(start_from_idle){
        determine_direction(entity_id, movement, position.get_position(),
            movement.get_current_path().get_next_position());
    }
    std::unique_ptr<events::event> started = std::make_unique<events::dog_started_path>(entity_id);
    event_interface::queue_event(started);
}
void systems::movement_system::create_path_to(size_t entity_id, Vector2 destination,
    const std::vector<Vector2>& checkpoints, path::assignment mode){
    auto* movement = component_managers::entity_movement_manager_.get_component(entity_id);
    auto* position = component_managers::entity_positional_manager_.get_component(entity_id);
    if(movement == nullptr or position == nullptr){ return; }

    auto source = (mode == path::append and not movement->get_paths().empty())
        ? movement->get_paths().back().get_destination()
        : position->get_position();

    debug::log("[movement_system::create_path_to] dog: " + std::to_string(entity_id)
        + ", source: " + raglib::vector_to_string(source)
        + ", destination: " + raglib::vector_to_string(destination)
        + ", checkpoints: " + std::to_string(checkpoints.size()));

    // * every leg is built before any of it is committed - a route that failed
    // * halfway would strand the dog at a checkpoint with no way on
    std::vector<path::path> legs;
    if(not build_legs(source, movement->get_direction_scalar(), destination,
        entity_id, std::nullopt, checkpoints, legs)){
        debug::log("[movement_system::create_path_to] route FAILED from "
            + raglib::vector_to_string(source) + " to "
            + raglib::vector_to_string(destination) + " - whole route abandoned");
        return;
    }
    commit_route(entity_id, *movement, *position, mode, std::move(legs));
}

void systems::movement_system::create_path_to_entity(size_t entity_id, size_t destination_entity,
    const std::vector<Vector2>& checkpoints, path::assignment mode){
    auto* movement = component_managers::entity_movement_manager_.get_component(entity_id);
    auto* position = component_managers::entity_positional_manager_.get_component(entity_id);
    if(movement == nullptr or position == nullptr){ return; }

    auto source = (mode == path::append and not movement->get_paths().empty())
        ? movement->get_paths().back().get_destination()
        : position->get_position();

    auto* destination_position = component_managers::entity_positional_manager_.get_component(destination_entity);
    if(destination_position == nullptr){
        debug::log("[movement_system::create_path_to_entity] destination entity has no position, entity: "
            + std::to_string(destination_entity) + " - route abandoned");
        return;
    }
    auto destination = destination_position->get_position();

    // * the interaction offset moves the destination to a free slot around the
    // * entity, not onto the entity itself - a dog pathing to the table's own
    // * position would be pathing into an occupied, unwalkable node
    auto interactable = component_managers::entity_interactable_manager_.get_component(destination_entity);
    auto interaction_offset = interactable
        ? interactable->get_interaction_offset(source, destination, entity_id, destination_entity)
        : std::nullopt;
    if(not interaction_offset.has_value()){
        debug::log("[movement_system::create_path_to_entity] no free interaction slot, entity: "
            + std::to_string(destination_entity) + " - route abandoned");
        return;
    }
    destination = Vector2Add(destination, interaction_offset.value());
    debug::log("[movement_system::create_path_to_entity] dog: " + std::to_string(entity_id)
        + ", source: " + raglib::vector_to_string(source)
        + ", destination entity: " + std::to_string(destination_entity)
        + ", resolved destination: " + raglib::vector_to_string(destination)
        + ", checkpoints: " + std::to_string(checkpoints.size()));

    std::vector<path::path> legs;
    if(not build_legs(source, movement->get_direction_scalar(), destination,
        entity_id, destination_entity, checkpoints, legs)){
        debug::log("[movement_system::create_path_to_entity] route FAILED from "
            + raglib::vector_to_string(source) + " to "
            + raglib::vector_to_string(destination) + " - whole route abandoned");
        return;
    }
    commit_route(entity_id, *movement, *position, mode, std::move(legs));
}
// * each axis is set independently, so a target that differs on both gives a
// * diagonal heading rather than the x-first L-walk a single direction index
// * forced. normalising is what keeps a diagonal the same speed as a cardinal -
// * an un-normalised {1,1} moves 1.41x too fast.
// * facing is deliberately not taken from the same value: only an x difference
// * turns the sprite, so walking straight up or down leaves the dog facing
// * whichever way it already was.
void systems::movement_system::determine_direction(size_t id, components::movement_component& movement,
    Vector2 position, Vector2 target){
    auto axes = Vector2Subtract(target, position);
    if(Vector2Equals(axes, Vector2Zero())){ return; }

    movement.set_direction_scalar(Vector2Normalize(axes));
    if(axes.x == 0.0f){ return; }
    component_helpers::set_facing_index(id, axes.x > 0.0f
        ? level_config::directions::right
        : level_config::directions::left);
}

void systems::movement_system::pause_paths_to(size_t destination_entity){
    for(auto& [target_entity, movement] : component_managers::entity_movement_manager_){
        if(movement.get_paths().empty()){ continue; }
        if(movement.get_paths().back().get_destination_entity() != destination_entity){ continue; }
        movement.get_current_path().pause();

        auto* position = component_managers::entity_positional_manager_.get_component(target_entity);
        if(position == nullptr){ continue; }
        std::unique_ptr<events::event> completed = std::make_unique<events::dog_completed_path>(
            target_entity, position->get_position());
        event_interface::queue_event(completed);
    }
}
void systems::movement_system::recalculate_path_to(size_t destination_entity){
    for(auto& [target_entity, movement] : component_managers::entity_movement_manager_){
        if(movement.get_paths().empty()){ continue; }
        if(movement.get_paths().back().get_destination_entity() != destination_entity){ continue; }

        std::vector<Vector2> checkpoints;
        if(movement.get_paths().size() > 1){
            checkpoints.push_back(movement.get_current_path().get_destination());
        }
        create_path_to_entity(target_entity, destination_entity, checkpoints, path::replace);
    }
}
