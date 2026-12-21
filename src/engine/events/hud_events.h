#ifndef HUD_EVENTS_H
#define HUD_EVENTS_H

#include "event_core.h"

namespace events{

    class hover_hud_entity : public event{
        public: // * constructor and op overloads
            hover_hud_entity(int prev_hovered, int current_hovered, Vector2 prev_hovered_position)
            :event(ids::hover_hud_entity_id), current_hovered_(current_hovered), prev_hovered_(prev_hovered),
            prev_hovered_position_(prev_hovered_position){}
        public: // * methods
            int get_current_hovered() const{
                return current_hovered_;
            }
            int get_previous_hovered() const{
                return prev_hovered_;
            }
            static int get_static_type(){
                return ids::hover_hud_entity_id;
            }
            Vector2 get_previous_hovered_position() const{
                return prev_hovered_position_;
            }
        private: // * methods and fields
            const int current_hovered_;
            const int prev_hovered_;
            const Vector2 prev_hovered_position_;
    };
    class item_from_inventory : public event{
        public: // * constructor and op overloads
            item_from_inventory(size_t category, size_t item_id, size_t button)
            :event(ids::item_from_inventory_id), button_(button), category_(category), item_(item_id){}
        public: // * methods
            static int get_static_type(){
                return ids::item_from_inventory_id;
            }
            size_t get_button() const{
                return button_;
            }
            size_t get_category() const{
                return category_;
            }
            size_t get_item_id() const{
                return item_;
            }
        private: // * methods and fields
            const size_t button_;
            const size_t category_;
            const size_t item_;
    };
}
#endif
