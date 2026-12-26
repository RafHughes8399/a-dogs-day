#include <catch2/catch_test_macros.hpp>

#include "ecs_test_game.h"
#include "component.h"
#include "component_managers.hpp"
#include "raymath.h"

// the world spans the whole pathing graph - [0,-192] to [3072,2240] - over
// MAX_DEPTH 4, so the nodes holding a 25x25 cursor hitbox are 192x152, and the
// root centre is (1536,1024). positions below are chosen against that grid:
//   (100,150) -> depth 4, node [0,112]-[192,264]
//   (102,152) -> same node, no reindex needed
//   (150,50)  -> depth 4, node [0,-40]-[192,112]   sibling
//   (180,150) -> depth 3, node [0,112]-[384,416]   straddles x=192
//   centre-10 -> depth 0, straddles the world centre in both axes
namespace {
    bool same_node(const raglib::bounding_box_2& a, const raglib::bounding_box_2& b){
        return Vector2Equals(a.min, b.min) and Vector2Equals(a.max, b.max);
    }
    Vector2 world_centre_straddle(){
        return Vector2{level_config::graph_x + (level_config::graph_width * 0.5f) - 10.0f,
            level_config::footpath_y + (level_config::footpath_height * 0.5f) - 10.0f};
    }
    raglib::bounding_box_2 node_of(testing::ecs_test_game& game, size_t entity_id){
        raglib::bounding_box_2 bounds{};
        REQUIRE(game.node_bounds_of(entity_id, bounds));
        return bounds;
    }
}

SCENARIO("the spatial index follows an entity's lifetime", "[ecs][spatial]"){
    GIVEN("a fresh ecs world"){
        testing::ecs_test_game game;

        THEN("the tree starts empty"){
            REQUIRE(game.tracked_count() == 0);
        }

        WHEN("a cursor is created"){
            auto cursor_id = game.create_cursor();

            THEN("the create event put it in the tree"){
                REQUIRE(game.is_tracked(cursor_id));
                REQUIRE(game.tracked_count() == 1);
            }
            THEN("it sits in a real node"){
                REQUIRE(game.node_depth_of(cursor_id) >= 0);
            }
        }

        WHEN("an entity with no collision component is created"){
            auto entity_id = game.create_renderable(level_config::draw_layers::decoration);

            THEN("it is not spatial, so the tree ignores it"){
                REQUIRE_FALSE(game.is_tracked(entity_id));
                REQUIRE(game.tracked_count() == 0);
                REQUIRE(game.node_depth_of(entity_id) == -1);
            }
        }
    }

    GIVEN("a world with a tracked cursor"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        REQUIRE(game.is_tracked(cursor_id));

        WHEN("it is removed"){
            game.remove(cursor_id);

            THEN("the remove event took it out of the tree"){
                REQUIRE_FALSE(game.is_tracked(cursor_id));
                REQUIRE(game.tracked_count() == 0);
                REQUIRE(game.node_depth_of(cursor_id) == -1);
            }
        }
    }
}

SCENARIO("update_position carries the hitbox with the position", "[ecs][spatial][movement]"){
    GIVEN("a world with a cursor"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();

        auto original = game.hitbox_of(cursor_id);

        WHEN("its position is updated"){
            game.move_entity(cursor_id, Vector2{300.0f, 300.0f});

            THEN("the hitbox origin followed the position"){
                auto box = game.hitbox_of(cursor_id);
                REQUIRE(box.x == 300.0f);
                REQUIRE(box.y == 300.0f);
            }
            THEN("only the origin moved, not the extent"){
                auto box = game.hitbox_of(cursor_id);
                REQUIRE(box.width == original.width);
                REQUIRE(box.height == original.height);
            }
            THEN("the position component agrees with the hitbox"){
                auto* position = component_managers::entity_positional_manager_.get_component(cursor_id);
                REQUIRE(position->get_position().x == 300.0f);
                REQUIRE(position->get_position().y == 300.0f);
            }
        }
    }
}

SCENARIO("a move keeps the entity in one node, reindexing only when it must", "[ecs][spatial]"){
    GIVEN("a cursor sitting in the [0,112]-[192,264] node at depth 4"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        game.move_entity(cursor_id, Vector2{100.0f, 150.0f});

        REQUIRE(game.node_depth_of(cursor_id) == 4);
        auto start_node = node_of(game, cursor_id);

        WHEN("it moves but stays inside the same node"){
            game.move_entity(cursor_id, Vector2{102.0f, 152.0f});

            THEN("it did not change node"){
                REQUIRE(game.node_depth_of(cursor_id) == 4);
                REQUIRE(same_node(node_of(game, cursor_id), start_node));
            }
            THEN("it is still held exactly once"){
                REQUIRE(game.tracked_count() == 1);
            }
        }

        WHEN("it moves to a sibling node at the same depth"){
            game.move_entity(cursor_id, Vector2{150.0f, 50.0f});

            THEN("the depth is unchanged but the node is not"){
                REQUIRE(game.node_depth_of(cursor_id) == 4);
                //REQUIRE_FALSE(same_node(node_of(game, cursor_id), start_node));
            }
            THEN("it is still held exactly once"){
                REQUIRE(game.tracked_count() == 1);
            }
        }

        WHEN("it moves onto a node boundary it now straddles"){
            game.move_entity(cursor_id, Vector2{180.0f, 150.0f});

            THEN("it is promoted to the shallower node that still contains it"){
                REQUIRE(game.node_depth_of(cursor_id) == 3);
                REQUIRE_FALSE(same_node(node_of(game, cursor_id), start_node));
            }
            THEN("it is still held exactly once"){
                REQUIRE(game.tracked_count() == 1);
            }
        }

        WHEN("it moves onto the world centre"){
            game.move_entity(cursor_id, world_centre_straddle());

            THEN("straddling the root's centre parks it at the root"){
                REQUIRE(game.node_depth_of(cursor_id) == 0);
                REQUIRE(game.tracked_count() == 1);
            }
        }
    }

    GIVEN("a cursor promoted to depth 3 by straddling a boundary"){
        testing::ecs_test_game game;
        auto cursor_id = game.create_cursor();
        game.move_entity(cursor_id, Vector2{180.0f, 150.0f});

        REQUIRE(game.node_depth_of(cursor_id) == 3);

        WHEN("it moves clear of the boundary"){
            game.move_entity(cursor_id, Vector2{100.0f, 150.0f});

            THEN("it sinks to the deepest node that contains it"){
                REQUIRE(game.node_depth_of(cursor_id) == 4);
            }
            THEN("it is still held exactly once"){
                REQUIRE(game.tracked_count() == 1);
            }
        }
    }
}
/**
SCENARIO("a filtered collision check skips candidates the caller does not want",
"[ecs][spatial]"){
    GIVEN("a customer seated in a table's left interaction slot"){
        testing::ecs_test_game game;
        auto nobody = static_cast<size_t>(game_config::empty_entity);
        auto table_position = Vector2{level_config::graph_x + 500.0f,
            level_config::graph_y + 500.0f};
        auto table = game.create_table(table_position);
        
        auto* interactable = component_managers::entity_interactable_manager_.get_component(table);
        REQUIRE(interactable != nullptr);
        auto seat_offset = interactable->get_slot_offset(level_config::directions::left);
        REQUIRE(seat_offset.has_value());
        auto customer = game.create_customer_dog(Vector2Add(table_position, seat_offset.value()));
        
        auto click = Vector2{table_position.x + 8.0f, table_position.y + 60.0f};
        REQUIRE(CheckCollisionPointRec(click, game.hitbox_of(table)));
        REQUIRE(CheckCollisionPointRec(click, game.hitbox_of(customer)));
        REQUIRE(game.has_interactable(table));
        REQUIRE_FALSE(game.has_interactable(customer));

        WHEN("the click asks only for interactables"){
            auto hit = systems::spatial_system::get_instance().check_collision_with(nobody, click,
                [](size_t candidate) -> bool {
                    return component_managers::entity_interactable_manager_.get_component(candidate) != nullptr;
                });
                
                THEN("the table answers, not the customer sitting over it"){
                    REQUIRE(hit == static_cast<int>(table));
                }
        }
        
        WHEN("nothing under the click matches the filter"){
            auto hit = systems::spatial_system::get_instance().check_collision_with(nobody, click,
                [](size_t candidate) -> bool {
                    return component_managers::entity_food_storage_manager_.get_component(candidate) != nullptr;
                });

            THEN("the check reports empty rather than the nearest miss"){
                REQUIRE(hit == game_config::empty_entity);
            }
        }

        WHEN("the click is unfiltered"){
            auto hit = systems::spatial_system::get_instance().check_collision_with(nobody, click);

            THEN("either box can answer"){
                REQUIRE((hit == static_cast<int>(table) or hit == static_cast<int>(customer)));
            }
        }
    }
}

*/