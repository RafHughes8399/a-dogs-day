/**
 *  header file for the main game object, the final point of convergence for each system within the game
 * it is directly used in the main executable file
 *  author: raffa, October 25
 */
#ifndef GAME_H
#define GAME_H

#include "debug_log_interface.h"
#include "debug_logger.h"
#include "hud_systems/hud_systems.hpp"
#include "system.h"
#include <raylib.h>
namespace game{
    // owns the systems by value so they are destroyed inside main, while
    // events::global_dispatcher_ is still alive for them to unsubscribe from.
    // member declaration order is the tick order, reversed is the teardown order.
    class game {
        public: // * constructor and op overloads
            ~game() = default;
            // resolving every singleton here is what stands them up - and therefore
            // subscribes them - before init() creates the first entity
            game()
                : hud_(hud_systems::hud::get_instance()),
                hud_spatial_(hud_systems::hud_spatial_system::get_instance()),
                frame_count_(0),
                animation_(systems::animation_system::get_instance()),
                carrier_(systems::carrier_system::get_instance()),
                collision_(systems::collision_system::get_instance()),
                input_(systems::control_input_system::get_instance()),
                lifespan_(systems::entity_lifespan_system::get_instance()),
                interaction_(systems::interaction_system::get_instance()),
                inventory_(systems::inventory_system::get_instance()),
                menu_navigation_(systems::menu_navigation_system::get_instance()),
                movement_(systems::movement_system::get_instance()),
                npc_(systems::npc_system::get_instance()),
                quest_(systems::quest_system::get_instance()),
                rendering_(systems::rendering_system::get_instance()),
                selection_(systems::selection_system::get_instance()),
                shop_(systems::shop_system::get_instance()),
                spatial_(systems::spatial_system::get_instance()),
                state_machine_(systems::state_machine_system::get_instance()){}
            // systems subscribe handlers in their constructors, so they are
            // non-copyable and non-movable - and so is anything holding them.
            game(const game& other) = delete;
            game(game&& other) = delete;

            game& operator=(const game& other) = delete;
            game& operator=(game&& other) = delete;
        public: // * methods
            Camera2D& get_camera();
            void debug(float delta_time);
            // ctor stands the systems up, init populates the world - separate so
            // raylib is running before textures load, and re-runnable for reloads
            void init();
            void render(float delta_time);
            void update(float delta_time);
        private: // * methods and fields
            hud_systems::hud& hud_;
            hud_systems::hud_spatial_system& hud_spatial_;
            int frame_count_;
            systems::animation_system& animation_;
            systems::carrier_system& carrier_;
            systems::collision_system& collision_;
            systems::control_input_system& input_;
            systems::entity_lifespan_system& lifespan_;
            systems::interaction_system& interaction_;
            systems::inventory_system& inventory_;
            systems::menu_navigation_system& menu_navigation_;
            systems::movement_system& movement_;
            systems::npc_system& npc_;
            systems::quest_system& quest_;
            systems::rendering_system& rendering_;
            systems::selection_system& selection_;
            systems::shop_system& shop_;
            systems::spatial_system& spatial_;
            systems::state_machine_system& state_machine_;
    };
}
#endif
