#include <string>
#include <format>
#include "runtime/bus.hpp"
#include "register.hpp"

enum CoreError {
};

class Core {
    std::string name;
    Bus* bus;
    uint8_t idx;

    uint64_t pc = 0;

    public:
        Register<uint64_t> registers[32];
        Core(Bus* bus, uint8_t idx) {
            this->name = std::format("RV64GC:{}", idx);
            this->bus = bus;
            this->idx = idx;
            for (int i = 0; i < 32; i++) {
                registers[i].name = std::format("{} x{}", name, i);
            }
            info(std::format("Instantiated RV64GC core {}\n", idx));
        }

        std::string get_name() {
            return this->name;
        }

        uint8_t get_idx() {
            return this->idx;
        }

        CoreError tick() {
            uint32_t instr_raw = 0;
        }
};
