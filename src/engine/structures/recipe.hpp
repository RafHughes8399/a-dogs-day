#ifndef RECIPE_H
#define RECIPE_H
#include <stddef.h>
#include <stdint.h>
#include <optional>
#include <vector>
#include "sprite.h"
namespace recipe{
    class recipe{
        public:
            ~recipe() = default;
            recipe(size_t food, uint8_t duration, sprite::sprite& sprite)
            : food_id_(food), duration_(duration), elapsed_(0), sprite_(sprite){}
            recipe(const recipe& other) = default;
            recipe(recipe&& other) = default;

            recipe& operator=(const recipe& other) = delete;
            recipe& operator=(recipe&& other) = delete;

            void cook(float delta);
            size_t get_food_id() const;
            sprite::sprite& get_sprite();
            void materialise();
        private:
            const size_t food_id_;
            uint8_t duration_;
            uint8_t elapsed_;
            sprite::sprite sprite_;
    };
}
namespace recipe_builders{
    std::vector<recipe::recipe> build_recipes(const std::vector<size_t>& recipe_ids);
}

#endif