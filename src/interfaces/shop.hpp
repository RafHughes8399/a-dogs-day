#ifndef SHOP_HPP
#define SHOP_HPP

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace shop {
    class item_definition {
    public: // * constructor and op overloads
        ~item_definition() = default;
        item_definition(size_t id, std::string name, int price, int level_requirement)
        : level_requirement_(level_requirement), price_(price), id_(id), name_(std::move(name)){}
        item_definition(const item_definition& other) = default;
        item_definition(item_definition&& other) = default;

        item_definition& operator=(const item_definition& other) = default;
        item_definition& operator=(item_definition&& other) = default;
    public: // * methods
        bool is_unlocked(int level) const;
        const std::string& get_name() const;
        int get_level_requirement() const;
        int get_price() const;
        size_t get_id() const;
    private: // * methods and fields
        int level_requirement_;
        int price_;
        size_t id_;
        std::string name_;
    };

    class shop {
    public: // * constructor and op overloads
        ~shop() = default;
        shop() = default;
        shop(const shop& other) = default;
        shop(shop&& other) = default;

        shop& operator=(const shop& other) = default;
        shop& operator=(shop&& other) = default;
    public: // * methods
        bool buy(size_t item_id, int level, int& funds);
        bool can_buy(size_t item_id, int level, int funds) const;
        const std::vector<item_definition>& get_catalogue() const;
    private: // * methods and fields
        std::vector<item_definition> catalogue_;
    };
}
#endif
