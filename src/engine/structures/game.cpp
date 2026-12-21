#include "game.h"
#include "config/config.h"
#include "entity.h"
#include "testing_helpers.hpp"
#include <raylib.h>
#include "component_managers.hpp"
#include "component_helpers.hpp"
#include <algorithm>
#include <array>
#include <random>

Camera2D& game::game::get_camera(){
    return rendering_.get_camera();
}

void game::game::debug(float delta){
    (void) delta;
    debug::logger::get_instance().render();
    return;
}
void game::game::init(){
    // toggle subscribes the log handler, so it has to come first or every step
    // below logs into nothing
    debug::logger::get_instance().toggle();
    debug::log("[game::init, start] building the starting world");

    // the background is an entity now - position and renderable only, drawn by
    // the background layer like anything else. created first so it is bottom of
    // its layer's insertion order.
    auto background_id = lifespan_.create(&ecs_entities::build_background, level_config::background);
    debug::log("[game::init, built background] id "
        + std::to_string(background_id));

    // the player and its cursor - two entities, so two creates
    auto cursor_id = lifespan_.create(&ecs_entities::build_cursor, level_config::cursor);
    debug::log("[game::init, built cursor] id " + std::to_string(cursor_id));

    auto player_id = lifespan_.create([cursor_id](size_t id){
        ecs_entities::build_player(id, cursor_id);
    }, level_config::hud);
    debug::log("[game::init, built player] id " + std::to_string(player_id)
        + " holding cursor " + std::to_string(cursor_id));

    auto khiri_id = lifespan_.create([](size_t id) -> void {
        ecs_entities::build_khiri(id);
    }, level_config::dogs);
    debug::log("[game::init, built khiri] id " + std::to_string(khiri_id));

    auto mack_id = lifespan_.create([](size_t id) -> void {
        ecs_entities::build_mack(id);
    }, level_config::dogs);
    debug::log("[game::init, built mack] id " + std::to_string(mack_id));

    //* -------------------------------------------------- STATION CREATE --------------------------------------------------------------------
    auto counter = lifespan_.create_counter(entity_config::stations::wooden_food_counter, Vector2{level_config::edge_weight * 20, level_config::edge_weight * 5});
    for(int lasagna = 0; lasagna < game_config::counter_start_stock; ++lasagna){
        systems::food_item_system::get_instance().place_item(counter, entity_config::foods::lasagna);
    }
    systems::food_item_system::get_instance().place_item(counter, entity_config::foods::espresso);
    systems::food_item_system::get_instance().place_item(counter, entity_config::foods::cutlets);
    auto food_items = component_managers::entity_food_storage_manager_.get_component(counter)->size();
    /** a bit messy but we're going to create some items for the food counter to store */
    debug::log("[game::init, build counter]: id " + std::to_string(counter) + " with food items:  " + std::to_string(food_items));
    // this is injected here for testing purposes. not possible in the real game
    lifespan_.create_counter(entity_config::stations::wooden_food_counter, Vector2{level_config::edge_weight * 20, level_config::edge_weight * 10});
    lifespan_.create_table(entity_config::stations::dining_table, Vector2{level_config::edge_weight * 6, level_config::edge_weight * 6});
    lifespan_.create_table(entity_config::stations::tiled_table,Vector2{level_config::edge_weight * 10, level_config::edge_weight * 8});
    lifespan_.create_table(entity_config::stations::test_table,Vector2{level_config::edge_weight * 20, level_config::edge_weight * 8});

    std::array<size_t, 4> coloured_tables = {
        entity_config::stations::tiled_table_orange, entity_config::stations::tiled_table_red,
        entity_config::stations::tiled_table_green, entity_config::stations::tiled_table_blue};
    std::array<Vector2, 4> coloured_table_slots = {
        Vector2{level_config::edge_weight * 30, level_config::edge_weight * 6},
        Vector2{level_config::edge_weight * 40, level_config::edge_weight * 6},
        Vector2{level_config::edge_weight * 30, level_config::edge_weight * 22},
        Vector2{level_config::edge_weight * 40, level_config::edge_weight * 22}};
    std::shuffle(coloured_tables.begin(), coloured_tables.end(), std::mt19937{std::random_device{}()});
    for(size_t slot = 0; slot < coloured_tables.size(); ++slot){
        lifespan_.create_table(coloured_tables[slot], coloured_table_slots[slot]);
    }

   lifespan_.create_stove(Vector2{level_config::edge_weight * 14, level_config::edge_weight * 8});
   
    //* ------------------------------------------------- WAITER CREATE---------------------------------------------------------------------
    lifespan_.create_waiter_dog(entity_config::waiters::gianluca, Vector2 {level_config::edge_weight * 13, level_config::edge_weight * 6});
    lifespan_.create_waiter_dog(entity_config::waiters::lionel, Vector2{level_config::edge_weight * 20, level_config::edge_weight * 9});

    // * ----------------- DECORATIONS CREATE ------------------------------------------- // and some decorations
    lifespan_.create_decoration(entity_config::decorations::gargoyle,
        Vector2{level_config::edge_weight * 7,level_config::edge_weight *2});
    lifespan_.create_decoration(entity_config::decorations::poker_table,
        Vector2{level_config::edge_weight * 10,level_config::edge_weight *20});
    lifespan_.create_decoration(entity_config::decorations::dog_painting,
        Vector2{level_config::edge_weight * 9,level_config::edge_weight * 4});
    lifespan_.create_decoration(entity_config::decorations::frangipani,
        Vector2{level_config::edge_weight * 24,level_config::edge_weight * 14});
    lifespan_.create_decoration(entity_config::decorations::pavlov,
        Vector2{level_config::edge_weight * 12, level_config::edge_weight * 30});
    debug::log("[game::init, done] built "
        + std::to_string(component_helpers::num_registered_entity_components(khiri_id))
        + " components on khiri");
    debug::log("[game::init, done] built "
        + std::to_string(component_helpers::num_registered_entity_components(mack_id))
        + " components on mack");
    lifespan_.create_decoration(entity_config::decorations::ficus_lytra,
        Vector2{level_config::edge_weight * 30,level_config::edge_weight * 19});
    lifespan_.create_decoration(entity_config::decorations::polish_cow,
        Vector2{level_config::edge_weight * 18,level_config::edge_weight * 28});
    lifespan_.create_decoration(entity_config::decorations::conversation_pit,
        Vector2{level_config::edge_weight * 22,level_config::edge_weight * 26});
    lifespan_.create_decoration(entity_config::daft_pug, {level_config::edge_weight * 30, level_config::edge_weight * 10});
    const std::array<size_t, 8> stock_decorations = {
        entity_config::decorations::gargoyle, entity_config::decorations::poker_table,
        entity_config::decorations::dog_painting, entity_config::decorations::frangipani,
        entity_config::decorations::pavlov, entity_config::decorations::ficus_lytra,
        entity_config::decorations::polish_cow, entity_config::decorations::conversation_pit};
    const size_t stock_copies = 8;
    const float stock_gap = level_config::edge_weight * 0.5f;
    const float stock_left = level_config::edge_weight * 6;
    const float stock_right = level_config::edge_weight * 54;
    const float stock_bottom = level_config::edge_weight * 54;
    float stock_x = stock_left;
    float stock_y = level_config::edge_weight * 33;
    float stock_row_height = 0.0f;
    size_t stock_created = 0;
    for(size_t copy = 0; copy < stock_copies; ++copy){
        for(auto decoration : stock_decorations){
            auto size = items::item_encyclopedia::get_instance().definition_of(items::item_ref{entity_config::decoration_category, decoration}).get_size();
            if(stock_x + size.x > stock_right){
                stock_x = stock_left;
                stock_y += stock_row_height + stock_gap;
                stock_row_height = 0.0f;
            }
            if(stock_y + size.y > stock_bottom){ continue; }
            lifespan_.create_decoration(decoration, Vector2{stock_x, stock_y});
            stock_x += size.x + stock_gap;
            stock_row_height = std::max(stock_row_height, size.y);
            ++stock_created;
        }
    }
    debug::log("[game::init, stock decorations] created " + std::to_string(stock_created));
    menu_navigation_.init();
    inventory_.init();
    shop_.init();
    quest_.init();
    return;
}

void game::game::render(float delta){
    (void) delta;
    rendering_.render(frame_count_);
    hud_.render(frame_count_);
    rendering_.render_cursor(frame_count_);
    DrawFPS(25, 25);
    return;
}

void game::game::update(float delta){
    debug::logger::get_instance().set_frame(frame_count_);
    events::global_dispatcher_.process_events(delta);

    // tick order is the member declaration order in game.h
    lifespan_.update(delta);
    input_.update(delta);
    npc_.update(delta, frame_count_);
    movement_.update(delta);
    carrier_.update(delta);
    spatial_.update(delta);
    collision_.update(delta);
    interaction_.update(delta);
    state_machine_.update(delta);
    animation_.update(delta, frame_count_);
    hud_.update(delta);

    frame_count_++;
    if(frame_count_ == game_config::twenty_seconds){
        frame_count_ = 0;
    }
    return;
}
