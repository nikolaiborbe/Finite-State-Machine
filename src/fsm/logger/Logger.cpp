#include "./Logger.hpp"
#include <string_view>

std::string_view systemNameTranslator(LOGGER::SYSTEM_NAME name)
{
    switch (name) 
    {
        case LOGGER::SYSTEM_NAME::FSM_THREAD:
            return "FSM THREAD";
        case LOGGER::SYSTEM_NAME::NAVIGATION_THREAD:
            return "NAVIGATION THREAD";
        default: 
            return "UNKOWN SOURCE";
    }
}

std::string_view errorTranslator(LOGGER::ERROR err)
{
    switch (err) 
    {
        case LOGGER::ERROR::STM32_ERROR:
            return "STM32 ERROR";
        default: 
            return "UNKOWN ERROR";
    }
};

std::string_view statusTranslator(LOGGER::STATUS status)
{
    switch (status) 
    {
        case LOGGER::STATUS::OK:
            return "OK";
        case LOGGER::STATUS::WARNING:
            return "WARNING";
        default:
            return "UNKOWN";
    };
}

void LOGGER::displayMessage(LOGGER::STATUS status, LOGGER::SYSTEM_NAME name, const char *msg)
{
    std::cout << systemNameTranslator(name) << " " << statusTranslator(status) << std::endl;
    std::cout << msg << std::endl;
};

void LOGGER::displayMessage(ERROR error, SYSTEM_NAME name, const char *msg)
{
    std::cout << systemNameTranslator(name) << " " << errorTranslator(error) << std::endl;
    std::cout << msg << std::endl;
};
