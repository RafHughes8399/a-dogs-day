#ifndef RECIPE_H
#define RECIPE_H
#include <stddef.h>
#include <stdint.h>
#include <optional>
#include <vector>
#include "sprite.h"
namespace recipe{
    class recipe{
        public: // * constructor and op overloads
            ~recipe() = default;
            recipe(size_t food, uint8_t duration, sprite::sprite& sprite)
            : elapsed_(0), food_id_(food), sprite_(sprite), duration_(duration){}
            recipe(const recipe& other) = default;
            recipe(recipe&& other) = default;

            recipe& operator=(const recipe& other) = delete;
            recipe& operator=(recipe&& other) = delete;
        public: // * methods
            size_t get_food_id() const;
            sprite::sprite& get_sprite();
            void complete();
            void cook(float delta);
        private: // * methods and fields
            float elapsed_;
            const size_t food_id_;
            sprite::sprite sprite_;
            uint8_t duration_;
    };
}
namespace recipe_builders{
    std::vector<recipe::recipe> build_recipes(const std::vector<size_t>& recipe_ids);
}

#endif