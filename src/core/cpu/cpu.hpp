#include <cstdint>
#include "register.hpp"
#include "../../runtime/bus.hpp"

class CPU {
    public:
        CPU(Bus* bus) {
            this->bus = bus;
            for (int i = 0; i < 32; i++) {
                registers[i].name = std::format("x{}", i);
            }
        }

        Register<uint64_t> registers[32];
        Bus* bus;
};
