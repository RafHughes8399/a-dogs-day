#ifndef INTERFACE_SYSTEMS_HPP
#define INTERFACE_SYSTEMS_HPP
#include "component.h"
#include "config/config.h"
#include "events.h"
#include "events_interface.h"
#include "hud_events.h"
#include "menus.h"
#include "menu_factory.hpp"
#include <optional>
#include <vector>

namespace systems{
    class inventory_system {
    public: // * constructor and op overloads
        static inventory_system& get_instance(){
            static inventory_system instance;
            return instance;
        }
        ~inventory_system(){
            event_interface::unsubscribe<events::store_item>(store_item_handler_);
            event_interface::unsubscribe<events::item_from_inventory>(item_from_inventory_handler_);
        }
        inventory_system(const inventory_system& other) = delete;
        inventory_system(inventory_system&& other) = delete;

        inventory_system& operator=(const inventory_system& other) = delete;
        inventory_system& operator=(inventory_system&& other) = delete;
    public: // * methods
        bool take_item(size_t button);
        void init();
        void on_item_from_inventory(const events::item_from_inventory& event);
        void on_stored_item(const events::store_item& event);
    private: // * constructor
        inventory_system()
        : item_from_inventory_handler_([this](const events::item_from_inventory& event) -> void {on_item_from_inventory(event);}),
          store_item_handler_([this](const events::store_item& event) -> void {on_stored_item(event);}){
            event_interface::subscribe<events::store_item>(store_item_handler_);
            event_interface::subscribe<events::item_from_inventory>(item_from_inventory_handler_);
        }
    private: // * methods and fields
        bool store_item(const items::item_ref& ref);

        // * handlers *
        events::event_handler<events::item_from_inventory> item_from_inventory_handler_;
        events::event_handler<events::store_item> store_item_handler_;
    };
    class menu_navigation_system{
        public: // * constructor and op overloads
            static menu_navigation_system& get_instance(){
                static menu_navigation_system instance;
                return instance;
            }
            ~menu_navigation_system(){
                event_interface::unsubscribe<events::key_press>(key_press_handler_);
                event_interface::unsubscribe<events::item_from_inventory>(item_from_inventory_handler_);
            }
            menu_navigation_system(const menu_navigation_system& other) = delete;
            menu_navigation_system(menu_navigation_system&& other) = delete;

            menu_navigation_system& operator=(const menu_navigation_system& other) = delete;
            menu_navigation_system& operator=(menu_navigation_system&& other) = delete;
        public: // * methods
            const std::vector<size_t>& pages_of(size_t menu, size_t group = 0);
            size_t group_of(size_t menu);
            std::optional<size_t> active_page_of(size_t menu);
            std::vector<size_t> all_pages_of(size_t menu);
            void add_root(size_t menu, size_t root, size_t group = 0);
            void clear();
            void hide(size_t menu);
            void init();
            void next_page();
            void on_item_from_inventory(const events::item_from_inventory& event);
            void on_key_press(const events::key_press& event);
            void previous_page();
            void set_group(size_t menu, size_t group);
            void show(size_t menu);
        private: // * constructor
            menu_navigation_system()
            : menus_(),
              item_from_inventory_handler_([this](const events::item_from_inventory& event) -> void {on_item_from_inventory(event);}),
              key_press_handler_([this](const events::key_press& event) -> void {on_key_press(event);}){
                event_interface::subscribe<events::key_press>(key_press_handler_);
                event_interface::subscribe<events::item_from_inventory>(item_from_inventory_handler_);
            }
        private: // * methods and fields
            menus::menu_graph menus_;

            // * handlers *
            events::event_handler<events::item_from_inventory> item_from_inventory_handler_;
            events::event_handler<events::key_press> key_press_handler_;
    };
    class quest_system{
        public: // * constructor and op overloads
            static quest_system& get_instance(){
                static quest_system instance;
                return instance;

            }
            ~quest_system() = default;
            quest_system(const quest_system& other) = delete;
            quest_system(quest_system&& other) = delete;

            quest_system& operator=(const quest_system& other) = default;
            quest_system& operator=(quest_system&& other) = delete;
        public: // * methods
            void init();
        private: // * constructor
            quest_system() = default;
    };
    class shop_system{
        public: // * constructor and op overloads
            static shop_system& get_instance(){
                static shop_system instance;
                return instance;
            }
            ~shop_system() = default;
            shop_system(const shop_system& other) = delete;
            shop_system(shop_system&& other) = delete;

            shop_system& operator=(const shop_system& other) = delete;
            shop_system& operator=(shop_system&& other) = delete;
        public: // * methods
            void init();
        private: // * constructor
            shop_system() = default;
    };
}

#endif
