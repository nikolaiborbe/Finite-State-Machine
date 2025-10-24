#include "fsm.hpp"
#include <cassert>
// #include "logger/Logger.hpp"

// TODO:
// - [ ] default "StateTemplate" is being used and not the individual state implementations. (using
// templates might solve this).
// - [ ] Write Wiki "Introduction to the FSM".

// State* StateMachine::currentState = &StateMachine::IDLE;
Safe safe_state(std::vector<Transition> { Transition {} });
Idle idle_state(std::vector<Transition> { Transition { Event::EVENT_BURN, &safe_state } });

StateTemplate* current_state = &idle_state;

uint64_t tim = 0;

void timer(uint64_t& timer) { (timer)++; }
EventMachine EventMachine;

void StateMachine::run()
{
    while (true)
    {
        // set a timer tick
        timer(tim);

        // check for transition
        for (auto possible_transition : current_state->possible_transitions)
        {
            if (EventMachine.is_event_active(possible_transition.event))
            {
                current_state = possible_transition.next_state;
                current_state->enter_new_state(tim);
            }
        }

        // update valves based on the current state
        set_valve_positions(tim);

        current_state->update(tim);
    };
};

void Idle::enter_new_state(const uint64_t& current_time)
{
    set_time(current_time);
    std::cout << "enter function for idle" << std::endl;
}

void Idle::update(const uint64_t& current_time)
{
    uint64_t time_in_update = current_time - this->get_time();
    std::cout << "idle update function" << std::endl;

    if (time_in_update > 10)
    {
        EventMachine.set_event(Event::EVENT_BURN, true);
    }
}

void Safe::enter_new_state(const uint64_t& current_time)
{
    set_time(current_time);
    std::cout << "enter function for safe" << std::endl;
}

void Safe::update(const uint64_t& current_time)
{
    uint64_t time_in_update = current_time - this->get_time();
    std::cout << "update function for safe" << std::endl;
    if (time_in_update > 10)
    {
        assert(false);
    }
}
// LOGGER::STATUS StateMachine::setNextState(STATE_NAME name)
// {
//     for (State* const state : this->currState->possibleNextStates)
//     {
//         if (state->name == name)
//         {
//             this->currState = state;
//             return LOGGER::STATUS::OK;
//         }
//     }

//     return LOGGER::STATUS::ERROR;
// }
