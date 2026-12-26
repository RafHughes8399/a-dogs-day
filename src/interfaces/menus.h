#ifndef MENU_H
#define MENU_H

#include <optional>
#include <utility>
#include <vector>

#include "config/config.h"
namespace menus{
    enum menu_ids{
        blank = 0,
        pause = 1,
        tab = 2,
        inventory = 3,
        map = 4,
        shop = 5,
        quest = 6,
        menu_ids_size
    };
    class menu_graph{
        public: // * types
            class node{
                public: // * constructor and op overloads
                    ~node() = default;
                    node(size_t id)
                    : group_(0), id_(id), active_(1, 0), roots_(1){}
                    node(const node& other) = default;
                    node(node&& other) = default;
                    node& operator=(const node& other) = default;
                    node& operator=(node&& other) = default;
                public: // * methods
                    const std::vector<size_t>& get_roots(size_t group = 0) const;
                    size_t get_group() const;
                    size_t get_id() const;
                    std::optional<size_t> get_active_root() const;
                    std::vector<size_t> get_all_roots() const;
                    void add_root(size_t root, size_t group = 0);
                    void clear();
                    void next_root();
                    void previous_root();
                    void set_group(size_t group);
                private: // * methods and fields
                    void ensure_group(size_t group);
                    size_t group_;
                    size_t id_;
                    std::vector<size_t> active_;
                    std::vector<std::vector<size_t>> roots_;
            };
            class edge{
                public: // * constructor and op overloads
                    ~edge() = default;
                    edge(int key, size_t destination)
                    : key_(key), destination_(destination){}
                    edge(const edge& other) = default;
                    edge(edge&& other) = default;
                    edge& operator=(const edge& other) = default;
                    edge& operator=(edge&& other) = default;
                public: // * methods
                    int get_key() const;
                    size_t get_destination() const;
                private: // * methods and fields
                    int key_;
                    size_t destination_;
            };
        public: // * constructor and op overloads
            ~menu_graph() = default;
            menu_graph()
            : current_(menu_ids::blank), graph_(){
                build_graph();
            }
            menu_graph(const menu_graph& other) = default;
            menu_graph(menu_graph&& other) = default;
            menu_graph& operator=(const menu_graph& other) = delete;
            menu_graph& operator=(menu_graph&& other) = delete;
        public: // * methods and fields
            node& get_node(size_t menu);
            size_t navigate(int key);
            void add_root(size_t menu, size_t root, size_t group = 0);
            void reset();
            size_t current_;
        private: // * methods and fields
            void build_graph();
            std::vector<std::pair<node, std::vector<edge>>> graph_;
    };
}
#endif
