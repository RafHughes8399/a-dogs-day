#ifndef COLOUR_REPLACER_H
#define COLOUR_REPLACER_H

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "raylib.h"

namespace colour_replacement{
    class colour_order{
        public: // * constructor and op overloads
            bool operator()(const Color& lhs, const Color& rhs) const;
    };
    using colour_map = std::map<Color, Color, colour_order>;

    class colour_replacer{
        public: // * constructor and op overloads
            colour_replacer(std::string path, colour_map replacements, Color primary);
            ~colour_replacer();
            colour_replacer(const colour_replacer& other) = delete;
            colour_replacer(colour_replacer&& other) = delete;

            colour_replacer& operator=(const colour_replacer& other) = delete;
            colour_replacer& operator=(colour_replacer&& other) = delete;
        public: // * methods
            bool export_copy() const;
            bool is_loaded() const;
            const Image& get_copy() const;
            const Image& get_image() const;
            std::string get_output_path() const;
            std::string get_suffix() const;
            void replace();
        private: // * methods and fields
            Color primary_;
            colour_map reslots_;
            std::string path_;
            Image image_;
            Image copy_;
    };

    colour_map build_colour_map(const std::vector<Color>& bases, const std::vector<Color>& destinations);
    std::string colour_to_hex(Color colour);
    bool hex_to_colour(const std::string& hex, Color& colour);
    std::string suffixed_path(const std::string& path, const std::string& suffix);

    std::vector<std::string> replace_images(const std::vector<std::string>& paths,
        const std::vector<Color>& bases, const std::vector<Color>& destinations);

    std::vector<std::string> tiled_table_replacement(const std::vector<Color>& destinations);
    std::vector<std::string> khiri_dog_replacement(const std::vector<Color>& destinations);
    std::vector<std::string> mack_dog_replacement(const std::vector<Color>& destinations);
    std::vector<std::string> gianluca_dog_replacement(const std::vector<Color>& destinations);
    std::vector<std::string> lionel_dog_replacement(const std::vector<Color>& destinations);
}
#endif
