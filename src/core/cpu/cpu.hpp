#include <cstdint>
#include "core.hpp"
#include "../../runtime/bus.hpp"

class CPU {
    Bus* bus;

    public:
        Core cores[4];

        CPU(Bus* bus)
            : cores{Core(bus, 0), Core(bus, 1), Core(bus, 2), Core(bus, 3)}
            , bus(bus)
        {}
};
