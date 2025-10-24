#pragma once

#include "iostream"

namespace LOGGER
{
    enum SYSTEM_NAME
    {
        // Threads
        FSM_THREAD,
        PRESSURE_THREAD,
        SENSOR_THREAD,
        NAVIGATION_THREAD,

    };
    
    // only used when it is successfull
    enum STATUS 
    {
        OK,
        WARNING,
        ERROR
    };

    // Error type
    enum ERROR_TYPE
    {
        STM32_ERROR,
        MATH_ERROR,
    };


    static void displayMessage(STATUS status, SYSTEM_NAME name, const char* msg);
    static void displayMessage(STATUS status, ERROR_TYPE type, SYSTEM_NAME name, const char *msg);
};
