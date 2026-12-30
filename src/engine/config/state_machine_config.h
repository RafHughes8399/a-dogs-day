#ifndef STATE_MACHINE_CONFIG_H
#define STATE_MACHINE_CONFIG_H

#include "events/event_core.h"

namespace state_machine_config{
    enum cook_station_states{
        station_idle = 0,
        station_active,
        station_states_size
    };
    enum state_transitions{
        player_engaged = events::ids::player_engaged_id,
        player_disengaged = events::ids::player_disengaged_id
    };


    enum button_states{
        disabled = 0,
        enabled,
        hover,
        button_states_size
    };
    enum button_state_transitions{
        button_disabled = events::ids::button_disabled_id,
        button_enabled = events::ids::button_enabled_id,
        button_hover = events::ids::button_hover_id,
    };

    enum food_states{
        base = 0,
        being_eaten,
        food_states_size
    };
    enum food_state_transitions{
        started_eating = events::ids::order_served_id,
    };
}
#endif
