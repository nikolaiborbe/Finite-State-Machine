#include "fsm/fsm.hpp"
#include <algorithm>
#include <memory>

int main()
{
    auto FSM = std::make_unique<StateMachine>();
    FSM->run();

    return 1;
}