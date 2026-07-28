#include <iostream>
#include <cstdint>
#include <format>
#include "core/cpu/cpu.hpp"
#include "core/cpu/isa/decode.hpp"
#include "runtime/bus.hpp"
#include "runtime/logging.hpp"

class SerialPort: public MemoryRegion {
    private:
        std::vector<char> buffer;
    public:
        SerialPort(uint32_t address, uint32_t size) {
            this->base = address;
            this->size = size;
        }
        uint8_t load_u8(uint64_t addr) override {
            return 0;
        }
        void store_u8(uint64_t addr, uint8_t val) override {
            if (addr == 0) {
                trace(std::format("[COM1] Received Data: {}\n", val));
                buffer.push_back(val);
            }
            if (addr == 1 and val == 1) {
                info(std::format("[COM1] Internal Data: {}", std::string(buffer.begin(), buffer.end())));
            }
        }
};

int main() {
    Bus bus = Bus(0x80000000);

    CPU cpu = CPU(&bus);

    SerialPort port = SerialPort(0x3000, 0x10);

    bus.map_device(&port);

    for (char c: "Hello World!\n") {
        bus.store_u8(0x3000, c);
    }
    bus.store_u8(0x3001, 1);

    for (Core core : cpu.cores ){
        info(std::format("[CPU] Instantiated core {}\n", core.get_name()));
    }

    return 0;
}
