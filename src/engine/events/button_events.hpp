#ifndef BUTTON_EVENTS_H
#define BUTTON_EVENTS_H
#include "event_core.h"
namespace events{
    class button_enabled : public event{
        public: // * constructor and op overloads
            button_enabled(const size_t id)
			: event(ids::button_enabled_id), button_id_(id){}
        public : // * methods
            static int get_static_type(){
			    return ids::button_enabled_id;
		    }
            size_t get_button_id() const{
                return button_id_;
            }
        private : // * fields
            const size_t button_id_;
    };
    class button_disabled : public event{
        public: // * constructor and op overloads
            button_disabled(const size_t id)
			: event(ids::button_disabled_id), button_id_(id){}
        public : // * methods
            static int get_static_type(){
			    return ids::button_disabled_id;
		    }
            size_t get_button_id() const{
                return button_id_;
            }
        private : // * fields
            const size_t button_id_;
    };

}
#endif