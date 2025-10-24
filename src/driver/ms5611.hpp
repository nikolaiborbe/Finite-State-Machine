#pragma once

#include "driver.hpp"

class MS5611 : public Driver
{
public:
    static LOGGER::STATUS write();
    static LOGGER::STATUS read();

private:
};
