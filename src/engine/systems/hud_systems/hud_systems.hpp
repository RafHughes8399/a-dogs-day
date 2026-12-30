#ifndef HUD_SYSTEMS_H
#define HUD_SYSTEMS_H

#include <array>
#include <functional>

#include "component.h"
#include "component_managers.hpp"
#include "config/config.h"
#include "button_events.hpp"
#include "event_core.h"
#include "events.h"
#include "events_interface.h"
#include "config/game_config.h"
#include "input_events.h"
#include "quadtree.h"
#include "button_factory.hpp"
#include "queries.h"
#include "query_interface.h"
namespace hud_systems{
    class hud_spatial_system {
    public: // * constructor and op overloads
        static hud_spatial_system& get_instance(){
            static hud_spatial_system instance;
            return instance;
        }
        ~hud_spatial_system(){
            event_interface::unsubscribe<events::create_hud_element>(create_hud_element_handler_);
            event_interface::unsubscribe<events::remove_hud_element>(remove_hud_element_handler_);
            event_interface::unsubscribe<events::move_entity>(move_entity_handler_);
            event_interface::unsubscribe<events::camera_moved>(camera_moved_handler_);
            event_interface::unsubscribe<events::cursor_moved>(cursor_moved_handler_);
            event_interface::unsubscribe<events::button_hover>(button_hover_handler_);
        }
        hud_spatial_system(const hud_spatial_system& other) = delete;
        hud_spatial_system(hud_spatial_system&& other) = delete;

        hud_spatial_system& operator=(const hud_spatial_system& other) = delete;
        hud_spatial_system& operator=(hud_spatial_system&& other) = delete;
    public: // * methods
        bool is_tracked(size_t hud_id);
        int check_collision_with(Vector2 position);
        int check_collisions_with(size_t id, Rectangle box);
        size_t tracked_count();
        void clear();
        void on_camera_moved(const events::camera_moved& event);
        void on_created_hud_element(const events::create_hud_element& event);
        void on_cursor_moved(const events::cursor_moved& event);
        void on_button_hover(const events::button_hover& event);
        void on_moved_entity(const events::move_entity& event);
        void on_removed_hud_element(const events::remove_hud_element& event);
        void refresh_hover();
        void track(size_t hud_id);
        void untrack(size_t hud_id);
    private: // * constructor
        hud_spatial_system(raglib::bounding_box_2 world_bounds = raglib::bounding_box_2{
            Vector2{level_config::graph_x, level_config::graph_y},
            Vector2{level_config::graph_x + level_config::graph_width,
                level_config::footpath_y + level_config::footpath_height}})
        : elements_(world_bounds, MAX_DEPTH, component_managers::hud_collision_manager_),
          camera_moved_handler_([this](const events::camera_moved& event) -> void {on_camera_moved(event);}),
          create_hud_element_handler_([this](const events::create_hud_element& event) -> void {on_created_hud_element(event);}),
          cursor_moved_handler_([this](const events::cursor_moved& event) -> void {on_cursor_moved(event);}),
          button_hover_handler_([this](const events::button_hover& event) -> void {on_button_hover(event);}),
          move_entity_handler_([this](const events::move_entity& event) -> void {on_moved_entity(event);}),
          remove_hud_element_handler_([this](const events::remove_hud_element& event) -> void {on_removed_hud_element(event);}){
            event_interface::subscribe<events::create_hud_element>(create_hud_element_handler_);
            event_interface::subscribe<events::remove_hud_element>(remove_hud_element_handler_);
            event_interface::subscribe<events::move_entity>(move_entity_handler_);
            event_interface::subscribe<events::camera_moved>(camera_moved_handler_);
            event_interface::subscribe<events::cursor_moved>(cursor_moved_handler_);
            event_interface::subscribe<events::button_hover>(button_hover_handler_);
        }
    private: // * methods and fields
        bool is_hoverable_element(size_t element_id);
        bool is_hud_element_active(size_t element_id);
        void move_hud(components::hud_component& hud, Vector2 delta);
        int cursor_id_ = game_config::empty_entity;
        tree::ecs_quadtree elements_;

        // * handlers *
        events::event_handler<events::camera_moved> camera_moved_handler_;
        events::event_handler<events::create_hud_element> create_hud_element_handler_;
        events::event_handler<events::cursor_moved> cursor_moved_handler_;
        events::event_handler<events::button_hover> button_hover_handler_;
        events::event_handler<events::move_entity> move_entity_handler_;
        events::event_handler<events::remove_hud_element> remove_hud_element_handler_;
    };

    // rendering huyd elements
    class hud_rendering_system {
    public: // * constructor and op overloads
        static hud_rendering_system& get_instance(){
            static hud_rendering_system instance;
            return instance;
        }
        ~hud_rendering_system(){
            event_interface::unsubscribe<events::button_hover>(hover_handler_);
        }
        hud_rendering_system(const hud_rendering_system& other) = delete;
        hud_rendering_system(hud_rendering_system&& other) = delete;
        
        hud_rendering_system& operator=(const hud_rendering_system& other) = delete;
        hud_rendering_system& operator=(hud_rendering_system&& other) = delete;
    public: // * methods
        void on_hover_event(const events::button_hover& event);
        void render(int frame);
    private: // * constructor
            hud_rendering_system()
            : hover_handler_([this](const events::button_hover& event) -> void {on_hover_event(event);}){
                event_interface::subscribe<events::button_hover>(hover_handler_);
            }
    private: // * methods and fields

            // * handlers *
            events::event_handler<events::button_hover> hover_handler_;
    };
    class click_system {
    public: // * constructor and op overloads
        static click_system& get_instance(){
            static click_system instance;
            return instance;
        }
        ~click_system() = default;
        click_system(const click_system& other) = delete;
        click_system(click_system&& other) = delete;

        click_system& operator=(const click_system& other) = delete;
        click_system& operator=(click_system&& other) = delete;
    public: // * methods
        bool click(Vector2 position);
    private: // * constructor
        click_system()
        : defined_clicks_(){
            defined_clicks_[hud_config::click_actions::select_recipe] = select_recipe;
            defined_clicks_[hud_config::click_actions::change_page] = change_page;
            defined_clicks_[hud_config::click_actions::change_recipe] = change_recipe;
            defined_clicks_[hud_config::click_actions::move_decoration] = move_decoration;
            defined_clicks_[hud_config::click_actions::sell_decoration] = sell_decoration;
            defined_clicks_[hud_config::click_actions::store_item] = store_item;
            defined_clicks_[hud_config::click_actions::select_item] = select_item;
            defined_clicks_[hud_config::click_actions::change_category] = change_category;
        }
    private: // * methods and fields
        static void change_category(size_t button, const type_config::click_payload& payload);
        static void change_page(size_t button, const type_config::click_payload& payload);
        static void change_recipe(size_t button, const type_config::click_payload& payload);
        static void move_decoration(size_t button, const type_config::click_payload& payload);
        static void select_item(size_t button, const type_config::click_payload& payload);
        static void select_recipe(size_t button, const type_config::click_payload& payload);
        static void sell_decoration(size_t button, const type_config::click_payload& payload);
        static void store_item(size_t button, const type_config::click_payload& payload);
        std::array<std::function<void(size_t, const type_config::click_payload&)>, hud_config::click_actions::size> defined_clicks_;
    };
    // owns hud entity creation/destruction - the hud-side counterpart to
    // systems::entity_lifespan_system, which is the sole id allocator both sides
    // call into
    class hud_lifespan_system {
    public: // * constructor and op overloads
        static hud_lifespan_system& get_instance(){
            static hud_lifespan_system instance;
            return instance;
        }
        ~hud_lifespan_system() = default;
        hud_lifespan_system(const hud_lifespan_system& other) = delete;
        hud_lifespan_system(hud_lifespan_system&& other) = delete;

        hud_lifespan_system& operator=(const hud_lifespan_system& other) = delete;
        hud_lifespan_system& operator=(hud_lifespan_system&& other) = delete;
    public: // * methods
        size_t create_element(size_t owner, std::function<void(size_t)> build);
        size_t create_inventory_head(size_t category = entity_config::decoration_category);
        size_t create_inventory_menu(size_t category = entity_config::decoration_category);
        size_t create_inventory_tail(size_t previous_tail, size_t category = entity_config::decoration_category);
        size_t create_menu_page(std::function<void(size_t)> build);
        size_t create_quest_menu();
        size_t create_recipe_icon(size_t owner, Vector2 position, components::recipes_component* recipes);
        size_t create_shop_menu();
        size_t create_text(size_t owner, Vector2 position, std::string text, Font font, float font_size, float spacing,  Color tint);
        std::optional<size_t> request_button(size_t owner, size_t kind, Vector2 position, size_t subject = 0);
        void destroy_element(size_t hud_id);
        void destroy_elements_of(size_t owner);
    private: // * constructor
        hud_lifespan_system() = default;
    };
    // storing hud elements
    // processing hud behaviours
    // and then the hud as a whole that has the instances of the
    class hover_system{
        public: // * constructor and op overloads
        static hover_system& get_instance(){
            static hover_system instance;
            return instance;
        }
        ~hover_system(){
            event_interface::unsubscribe<events::remove_hud_element>(remove_hud_element_handler_);
        }
        hover_system(const hover_system& other) = delete;
        hover_system(hover_system&& other) = delete;

        hover_system& operator=(const hover_system& other) = delete;
        hover_system& operator=(hover_system&& other) = delete;
        public: // * methods
        int hovered() const{
            return hovered_element_id_;
        }
        void hover(size_t id);
        void on_removed_hud_element(const events::remove_hud_element& event);
        void unhover();
        void unregister_hover_component(size_t entity);
        private: // * constructor
            hover_system()
            : remove_hud_element_handler_([this](const events::remove_hud_element& event) -> void {on_removed_hud_element(event);}){
                event_interface::subscribe<events::remove_hud_element>(remove_hud_element_handler_);
            }
        private: // * methods and fields
            int hovered_element_id_ = game_config::empty_entity;
            Vector2 pre_hover_position = game_config::dead_vector;

            // * handlers *
            events::event_handler<events::remove_hud_element> remove_hud_element_handler_;
    };
    class text_system {
    public: // * constructor and op overloads
        static text_system& get_instance(){
            static text_system instance;
            return instance;
        }
        ~text_system() = default;
        text_system(const text_system& other) = delete;
        text_system(text_system&& other) = delete;

        text_system& operator=(const text_system& other) = delete;
        text_system& operator=(text_system&& other) = delete;
    public: // * methods
        void render();
        void update_counter_text(size_t counter_id);
    private: // * constructor
        text_system() = default;
    };
    
    class hud {
    public: // * constructor and op overloads
        static hud& get_instance(){
            static hud instance;
            return instance;
        }
        ~hud(){
            event_interface::unsubscribe<events::entity_selected>(entity_selected_handler_);
            event_interface::unsubscribe<events::entity_deselected>(entity_deselected_handler_);
            query_interface::unsubscribe<queries::create_hud_button_query>(create_hud_button_handler_);
        }
        hud(const hud& other) = delete;
        hud(hud&& other) = delete;
        
        hud& operator=(const hud& other) = delete;
        hud& operator=(hud&& other) = delete;
    public: // * methods
        queries::query_result on_create_hud_button(const queries::create_hud_button_query& query);
        void init();
        void on_entity_deselected(const events::entity_deselected& event);
        void on_entity_selected(const events::entity_selected& event);
        void render(int frame);
        void update(float delta_time);
    private: // * constructor
        hud()
        : clicks_(click_system::get_instance()),
          hud_rendering_(hud_rendering_system::get_instance()),
          text_(text_system::get_instance()),
          entity_deselected_handler_([this](const events::entity_deselected& event) -> void {on_entity_deselected(event);}),
          entity_selected_handler_([this](const events::entity_selected& event) -> void {on_entity_selected(event);}),
          create_hud_button_handler_([this](const queries::create_hud_button_query& query) -> queries::query_result {return on_create_hud_button(query);}){
            event_interface::subscribe<events::entity_selected>(entity_selected_handler_);
            event_interface::subscribe<events::entity_deselected>(entity_deselected_handler_);
            query_interface::subscribe<queries::create_hud_button_query>(create_hud_button_handler_);
        }
    private: // * methods and fields
        
        click_system& clicks_;
        hud_rendering_system& hud_rendering_;
        text_system& text_;

        // * handlers *
        events::event_handler<events::entity_deselected> entity_deselected_handler_;
        events::event_handler<events::entity_selected> entity_selected_handler_;
        queries::query_handler<queries::create_hud_button_query> create_hud_button_handler_;
    };
}
#endif
