#pragma once
// #include "logger/Logger.hpp"
#include <array>
#include <iostream>
#include <vector>

#include "valves.hpp"

struct State;
class EventMachine;
class StateTemplate;

enum STATE_NAME
{
    SAFE,
    IDLE,
    ALL_FILL,
    DROUGE_FILL_CLOSE,
    MAIN_FILL_CLOSE,
    FLOTATION_FILL_CLOSE,
    ARMED,
    POWERED
};

struct ValvePosition {
    int x;
    int y;
};

struct ValvePositions {
    ValvePosition mov;
    ValvePosition idk;
};

enum Event
{
    EVENT_BURN,
    EVENT_FIRE,
    EVENT_SAFE,

    EVENT_ENUM_SIZE
};

struct Transition {
    Event event;
    StateTemplate* next_state;
};

class StateMachine {
private:
    static State* currentState;

public:
    StateMachine() = default;
    ~StateMachine() = default;

    static void init();
    static void run();

private:
};

class EventMachine {
public:
    EventMachine()
        : m_events({})
    {
    }
    ~EventMachine() = default;

    bool is_event_active(Event event)
    {
        if (m_events[event])
        {
            set_event(event, false);
            return true;
        }
        else
            return false;
    };

    // true = on, false = off
    void set_event(Event event, bool status) { m_events[event] = status; }

private:
    std::array<bool, Event::EVENT_ENUM_SIZE> m_events;
};

class StateTemplate {
public:
    StateTemplate(STATE_NAME name, std::vector<Transition> transitions)
        : m_name(name)
        , m_entry_time(0)
        , possible_transitions(std::move(transitions)) { };
    virtual ~StateTemplate() = default;

    void set_time(const uint64_t& time) { m_entry_time = time; };
    uint64_t get_time() const { return m_entry_time; }

    virtual void enter_new_state(const uint64_t& current_time) { set_time(current_time); };

    // TODO: maybe consider renaming the update function
    virtual void update(const uint64_t& current_time) { std::cout << current_time << std::endl; }

    std::vector<Transition> possible_transitions;

private:
    STATE_NAME m_name;
    uint64_t m_entry_time {};
};

class Idle final : public StateTemplate {
public:
    Idle(std::vector<Transition> transitions)
        : StateTemplate(STATE_NAME::IDLE, std::move(transitions))
    {
    }

    void enter_new_state(const uint64_t& current_time) override;
    void update(const uint64_t& current_time) override;

private:
};

class Safe final : public StateTemplate {
public:
    Safe(std::vector<Transition> transitions)
        : StateTemplate(STATE_NAME::SAFE, std::move(transitions))
    {
    }
    void enter_new_state(const uint64_t& current_time) override;
    void update(const uint64_t& current_time) override;

private:
};