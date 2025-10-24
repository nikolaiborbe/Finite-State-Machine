#include "driver.hpp"

#if __EMULATE__
    LOGGER::STATUS Driver::write()
    {}
    LOGGER::STATUS Driver::read()
    {}
#else 
    LOGGER::STATUS Driver::write()
    {}

    LOGGER::STATUS Driver::read()
    {}

#endif // __EMULATE__
