#ifndef BUTTON_FACTORY_H
#define BUTTON_FACTORY_H
#include <array>
#include <functional>
#include "config/config.h"
#include "hud_element_builders.hpp"
#include "raylib.h"
namespace factories{
    class button_factory {
    public: // * constructor and op overloads
        static button_factory& get_instance(){
            static button_factory instance;
            return instance;
        }
        ~button_factory() = default;
        button_factory(const button_factory& other) = delete;
        button_factory(button_factory&& other) = delete;

        button_factory& operator=(const button_factory& other) = delete;
        button_factory& operator=(button_factory&& other) = delete;
    public: // * methods
        void build_button(size_t kind, size_t id, Vector2 position, size_t subject);
    private: // * constructor
        button_factory()
        :builders_({
            [](size_t id, Vector2 position, size_t) -> void {button_builders::build_move_decoration_button(id, position);},
            [](size_t id, Vector2 position, size_t) -> void {button_builders::build_sell_decoration_button(id, position);},
            [](size_t id, Vector2 position, size_t) -> void {button_builders::build_to_storage_decoration_button(id, position);},
            [](size_t id, Vector2 position, size_t subject) -> void {button_builders::build_inventory_item_button(id, position, subject);},
            [](size_t id, Vector2 position, size_t) -> void {button_builders::build_previous_page_navigation_button(id, position);},
            [](size_t id, Vector2 position, size_t) -> void {button_builders::build_next_page_navigation_button(id, position);},
            [](size_t id, Vector2 position, size_t subject) -> void {button_builders::build_inventory_category_button(id, position, subject);},
            [](size_t id, Vector2 position, size_t subject) -> void {button_builders::build_recipe_button(subject, id, position);},
            [](size_t id, Vector2 position, size_t) -> void {button_builders::build_previous_recipe_button(id, position);},
            [](size_t id, Vector2 position, size_t) -> void {button_builders::build_next_recipe_button(id, position);}
        }){

        }
    private: // * methods and fields
        std::array<std::function<void(size_t, Vector2, size_t)>, hud_config::button_kinds_size> builders_;
    };
}
#endif
