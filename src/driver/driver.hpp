#pragma once

namespace LOGGER
{
    enum STATUS {};
    enum ERROR_TYPE {};
}

class Driver
{
public:
    Driver();
    ~Driver();
    
    static LOGGER::STATUS write();
    static LOGGER::STATUS read();
private:

};
