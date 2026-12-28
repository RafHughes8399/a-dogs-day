#ifndef TYPE_CONFIG_H
#define TYPE_CONFIG_H

#include "item_ref.h"
#include "raylib.h"
#include <cstddef>
#include <variant>
#include <vector>

namespace type_config{
    // * an ordered run of world positions to walk through. Lives here rather
    // * than inside any one class so the graph, the query layer, the movement
    // * component and the dogs all name the same type.
    using path = std::vector<Vector2>;

    class recipe_choice{
        public: // * constructor and op overloads
            explicit recipe_choice(size_t food_id)
            : food_id_(food_id){}
        public: // * methods
            size_t get_food_id() const;
        private: // * methods and fields
            size_t food_id_;
    };
    class page_turn{
        public: // * constructor and op overloads
            explicit page_turn(int direction)
            : direction_(direction){}
        public: // * methods
            int get_direction() const;
        private: // * methods and fields
            int direction_;
    };
    class category_choice{
        public: // * constructor and op overloads
            explicit category_choice(size_t category)
            : category_(category){}
        public: // * methods
            size_t get_category() const;
        private: // * methods and fields
            size_t category_;
    };
    class item_choice{
        public: // * constructor and op overloads
            explicit item_choice(items::item_ref ref)
            : ref_(ref){}
        public: // * methods
            const items::item_ref& get_ref() const;
        private: // * methods and fields
            items::item_ref ref_;
    };
    using click_payload = std::variant<std::monostate, recipe_choice, page_turn, item_choice, category_choice>;
}
#endif
