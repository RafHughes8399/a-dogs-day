#ifndef HUD_H
#define HUD_H

#include "config/config.h"
#include "events.h"
#include "events_interface.h"
#include "items.h"
#include "sprite.h"
#include "texture.h"
#include <memory>
#include <vector>

#include <iostream>
namespace hud{
    // some habve a sprite, some are just a draw rectangle / draw line
    // here's some thinking, a hud elemetn will need to respond to events

    // previously I did a event strategy pattern, I dont mind that idea
    // can have multiple strategies
    // TODO (25 / 8 / 26) event strategies
    
    class hud_element{
        public: // * types
        // --------------------------- event handle strategies --------------------------------------//
        // allows for a hud element to have its own event handlder (or multiple)
        // parent handles construction, subscription and unsubscription, no it can;t because its tempalted
        class event_strategy{
            public: // * constructor and op overloads
                virtual ~event_strategy() = default;
                event_strategy(std::unique_ptr<events::event_handler_interface> handler)
                : handler_(std::move(handler)){
                }
                event_strategy(const event_strategy& other) = delete;
                event_strategy(event_strategy&& other) = default;

                event_strategy& operator=(const event_strategy& other) = delete;
                event_strategy& operator=(event_strategy&& other) = default;
            public: // * methods
                virtual void on_event(const events::event& event) = 0;
                virtual void subscribe() = 0;
                virtual void unsubscribe() = 0;
            protected: // * methods and fields
                std::unique_ptr<events::event_handler_interface> handler_;
        };
        class empty_handler_strategy : public event_strategy{
            public: // * constructor and op overloads
                empty_handler_strategy()
                : event_strategy(std::make_unique<events::event_handler<events::empty_event>>([this](const events::empty_event& event) -> void {on_event(event);})){}
            public: // * methods
                void on_event(const events::event& event) override{
                    // do nothing
                    (void) event;
                }
                void subscribe() override{
                    // do nothing
                    return;
                }
                void unsubscribe() override{
                    // do nothing
                    return;
                }
            private: // * methods and fields

                std::unique_ptr<events::event_handler<events::empty_event>> handler_;
        };
        class edit_wheel_strategy : public event_strategy{
            public: // * constructor and op overloads
                ~edit_wheel_strategy() override{
                    unsubscribe();
                }
                edit_wheel_strategy(sprite::sprite* sprite, Vector2* position)
                : event_strategy(std::make_unique<events::event_handler<events::edit_hold>>([this](const events::edit_hold& event) -> void {on_event(event);})), 
                sprite_(sprite), position_(position){
                    subscribe();
                }
            public: // * methods
                void on_event(const events::event& event) override{
                    const events::edit_hold& edit_event = static_cast<const events::edit_hold&>(event);
                    if(position_){
                        position_->x = edit_event.get_position().x;
                        position_->y = edit_event.get_position().y;
                    }
                    sprite_->get_animation().goto_frame(edit_event.get_edit_progress());
                }
                void subscribe() override{
                    auto* handler_cast = static_cast<events::event_handler<events::edit_hold>*>(handler_.get());
                    event_interface::subscribe<events::edit_hold>(*handler_cast);
                }
                void unsubscribe() override{
                    auto* handler_cast = static_cast<events::event_handler<events::edit_hold>*>(handler_.get());
                    event_interface::unsubscribe<events::edit_hold>(*handler_cast);
                }
            private: // * methods and fields
                sprite::sprite* const sprite_;
                Vector2* const position_;
        };
        // ------------------------------- event hand strategies --------------------------------------//
        // ------------------ draw strateiges --------------------------------------- //
        class draw_strategy{
            public: // * constructor and op overloads
            virtual ~draw_strategy() = default;
            draw_strategy(Vector2 position = Vector2Zero()) : position_(position) {}
            draw_strategy(const draw_strategy& other) = default;
            draw_strategy(draw_strategy&& other) = default;

            draw_strategy& operator=(const draw_strategy& other) = default;
            draw_strategy& operator=(draw_strategy&& other) = default;
            public: // * methods
            Vector2 get_position() { return position_; }
            Vector2* get_position_ptr() {return &position_;}
            virtual void draw() = 0;
            void set_position(Vector2 position) { position_ = position; }
            protected: // * methods and fields
            Vector2 position_;
        };
        class sprite_draw : public draw_strategy{
            public: // * constructor and op overloads
            sprite_draw(sprite::sprite sprite, Vector2 position = {0, 0})
            : draw_strategy(position), sprite_(sprite){
            }

            sprite_draw(const sprite_draw& other) = default;
            sprite_draw(sprite_draw&& other) = default;

            sprite_draw& operator=(const sprite_draw& other) = delete;
            sprite_draw& operator=(sprite_draw&& other) = delete;
            public: // * methods
            sprite::sprite* get_sprite() { return &sprite_; }
            void draw() override;
            private: // * methods and fields
            sprite::sprite sprite_;
        };
        
        class rectangle_draw : public draw_strategy{
            public: // * constructor and op overloads
                rectangle_draw(Rectangle rectangle, Color colour)
                : draw_strategy({rectangle.x, rectangle.y}), colour_(colour), rectangle_(rectangle){}

                rectangle_draw(const rectangle_draw& other) = default;
                rectangle_draw(rectangle_draw&& other) = default;

                rectangle_draw& operator=(const rectangle_draw& other) = default;
                rectangle_draw& operator=(rectangle_draw&& other) = default;
            public: // * methods
                void draw() override;
            private: // * methods and fields
                Color colour_; // damn american spelling
                Rectangle rectangle_;
        };
        class grid_draw : public draw_strategy{
            public: // * constructor and op overloads
                grid_draw(Vector2 position = {0, 0})
                : draw_strategy(position){}

                grid_draw(const grid_draw& other) = default;
                grid_draw(grid_draw&& other) = default;

                grid_draw& operator=(const grid_draw& other) = default;
                grid_draw& operator=(grid_draw&& other) = default;
            public: // * methods
                void draw() override;
        };
        public: // * constructor and op overloads
        // ------------------------ draw strategy --------------------------------------------------- // 
        // ----------------------------- hud element --------------------------------------------- //
            virtual ~hud_element() = default;
            hud_element(Rectangle outline, std::unique_ptr<draw_strategy> draw_strat, std::unique_ptr<event_strategy> event_strat)
            : outline_(outline), draw_strategy_(std::move(draw_strat)), event_handler_strategy_(std::move(event_strat)) {
                if(event_handler_strategy_ and draw_strategy_){
                }
            }

            hud_element(const hud_element& other) = delete;
            hud_element(hud_element&& other) = default;
            hud_element& operator=(const hud_element& other) = delete;
            hud_element& operator=(hud_element&& other) = default;
        public: // * methods
            Rectangle get_outline();
            Vector2 get_position();
            void draw();
            void set_position(Vector2 position);
        protected: // * methods and fields
            Rectangle outline_;
            std::unique_ptr<draw_strategy> draw_strategy_;
            std::unique_ptr<event_strategy> event_handler_strategy_;

    };
    class button : hud_element {
        public: // * constructor and op overloads
            // here specify what the draw strat type and event listener types are ? 
            button(Rectangle outline, std::unique_ptr<draw_strategy> sprite_draw, std::unique_ptr<event_strategy> event_handler)
            : hud_element(outline, std::move(sprite_draw), std::move(event_handler)){}

            
            button(const button& other) = delete;
            button(button&& other) = default;
            button& operator=(const button& other) = delete;
            button& operator=(button&& other) = default;
        public: // * methods
            //void on_menu_interact(const events::interact_menu& event);

            void press_button();
            //events::event_handler<events::interact_menu> menu_interact_handler_;
            void subscribe();
            void unsubscribe();
    };

    class hud{
        public: // * types
            enum hud_types{
                base = 0,
                editing = 1,
                carrying = 2,
                size = 3
            };
        public: // * constructor and op overloads
            ~hud(){
                if(enter_edit_mode_handler_){
                    event_interface::unsubscribe<events::enter_edit_mode>(*enter_edit_mode_handler_);
                }
                if(exit_edit_mode_handler_){
                    event_interface::unsubscribe<events::exit_edit_mode>(*exit_edit_mode_handler_);
                }
            }
            /** Default: no edit-mode listeners (menu HUDs). Player HUD calls subscribe_edit_mode_events()
             *  after elements are filled. On move, if the source had edit handlers we drop the old
             *  dispatcher registrations (they pointed at the source address) and re-subscribe on *this*. */
            hud()
            : index_(hud::hud_types::base), elements_(hud_types::size),
            enter_edit_mode_handler_(nullptr), exit_edit_mode_handler_(nullptr)
            {
                std::cout << "[hud constructor] : complete init list" << std::endl;
            }

            hud(const hud& other) = delete;
            hud(hud&& other) noexcept(false);
            hud& operator=(const hud& other) = delete;
            hud& operator=(hud&& other) noexcept(false);
        public: // * methods
            std::vector<std::unique_ptr<hud_element>>& get_hud();
            void add_element(std::unique_ptr<hud_element> element, size_t hud);
            void buttons_subscribe();
            void buttons_unsubscribe();
            void on_enter_edit_mode(const events::enter_edit_mode& event);
            void on_exit_edit_mode(const events::exit_edit_mode& event);
            void pick_hud(size_t index);
            void render();
            void subscribe_edit_mode_events();
        private: // * methods and fields
            size_t index_;
            std::vector<std::vector<std::unique_ptr<hud_element>>> elements_;

            // * handlers *
            std::unique_ptr<events::event_handler<events::enter_edit_mode>> enter_edit_mode_handler_;
            std::unique_ptr<events::event_handler<events::exit_edit_mode>> exit_edit_mode_handler_;

    };

    class hud_builder{
    public: // * methods
        button build_button();
        hud build_pause_menu_hud();
        hud build_player_hud();
        std::unique_ptr<hud_element> build_decoration_grid();
        std::unique_ptr<hud_element> build_decoration_overlay();
        // .....
        std::unique_ptr<hud_element> build_edit_wheel();
        // builder picks the strategy
        std::unique_ptr<hud_element> build_item_hud_element(items::food_item& item);
    };
    extern hud_builder h_builder_;

}
#endif 
