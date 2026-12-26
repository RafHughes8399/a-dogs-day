#ifndef RAGLIB_H
#define RAGLIB_H

#include <ostream>
#include "raylib.h"
#include "raymath.h"
#include <string>
namespace raglib{
    struct bounding_box_2{
        public: // * constructor and op overloads
        bool operator==(const bounding_box_2& other);
        public: // * methods and fields
        // framed as this.contains(other), is other inside this ?
        bool contains(const bounding_box_2& other) const;
        bool contains(const Rectangle& box) const;
        bool contains(const Vector2& position) const;
        Vector2 min;
        Vector2 max;
    };
    std::ostream& operator<<(std::ostream& stream, bounding_box_2& box);
    

    inline std::string vector_to_string(const Vector2& vector){
        return "{" + std::to_string(vector.x) + ", " + std::to_string(vector.y) + "}";
    }

}
#endif