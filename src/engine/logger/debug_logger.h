#ifndef DEBUG_LOGGER_H
#define DEBUG_LOGGER_H

#include "events.h"
#include "raylib.h"
#include "events_interface.h"

#include <deque>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

namespace debug{
    class logger{
        public: // * types
            class state{
                public: // * constructor and op overloads
                    virtual ~state() = default;
                    state() = default;
                    state(const state& other) = default;
                    state(state&& other) = default;

                    state& operator=(const state& other) = default;
                    state& operator=(state&& other) = default;
                public: // * methods
                    virtual void render(logger& logger) = 0;
            };

            class inactive : public state{
                public: // * methods
                    void render(logger& logger) override;
            };

            class active : public state{
                public: // * methods
                    void render(logger& logger) override;
            };
        public: // * constructor and op overloads
            static logger& get_instance();

            logger(const logger& other) = delete;
            logger(logger&& other) = delete;

            logger& operator=(const logger& other) = delete;
            logger& operator=(logger&& other) = delete;
        public: // * methods
            void on_debug_log_event(const events::debug_log& event);
            void render();
            void set_frame(int frame);
            void toggle();
        private: // * constructor
        logger()
            : active_(false), frame_(0), messages_({}), output_file_(get_log_file_path()),
            state_(std::make_unique<inactive>()),
            debug_log_handler_([this](const events::debug_log& event) -> void {on_debug_log_event(event);}){
                event_interface::subscribe<events::debug_log>(debug_log_handler_);
            }
            ~logger(){
                output_file_.close();
                event_interface::unsubscribe<events::debug_log>(debug_log_handler_);
            }
        private: // * methods and fields
            size_t get_num_log_files();
            std::filesystem::path get_log_file_path();
            std::string timestamp();
            void add_message(const std::string& message);
            void render_backdrop();
            void render_messages();
            bool active_;
            int frame_;
            // a std::queue would model the push_back / pop_front use exactly but
            // cannot be iterated, and every message is drawn every frame
            std::deque<std::string> messages_;
            std::ofstream output_file_;
            std::unique_ptr<state> state_;

            // * handlers *
            events::event_handler<events::debug_log> debug_log_handler_;
    };
}

#endif
