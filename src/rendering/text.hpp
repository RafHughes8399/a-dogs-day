#ifndef TEXT_H
#define TEXT_H 
#include <string>
#include "raylib.h"
namespace text{
    class text{
        public: // * constructors and ops
        ~text() = default;    
        text()
            : text_(){}
            text(std::string& text)
            :text_(text){}
            text(char* text)
            :text_(text){}

            text(const text& other) = default;
            text(text&& other) = default;

            text& operator=(const text& other) = default;
            text& operator=(text&& other) = default;
        public: // * methods
            const char* get_char_star_text() const; 
            std::string& get_string_text();
            size_t length() const;
            void render(Font font, Vector2 position, float font_size, float spacing, Color tint);
            void set_text(std::string new_text); 
        private: // * fields 
            std::string text_;
    };
}
#endif