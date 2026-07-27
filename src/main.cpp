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
                trace(std::format("Received Data: {}\n", val));
                buffer.push_back(val);
            }
            if (addr == 1 and val == 1) {
                info(std::format("Internal Data: {}\n", std::string(buffer.begin(), buffer.end())));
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

    info("\n");
    info("======== Testing ISA decoding ========\n");
    info("\n");

    decode_instruction(0x00A50533); // add   a0, a0, a0
    decode_instruction(0x40B50533); // sub   a0, a0, a1
    decode_instruction(0x00C58633); // add   a2, a1, a2
    decode_instruction(0x0007A783); // lw    a5, 0(a5)
    decode_instruction(0x00F72023); // sw    a5, 0(a4)
    decode_instruction(0x00279793); // slli  a5, a5, 2
    decode_instruction(0x00279713); // slli  a4, a5, 2
    decode_instruction(0x00008067); // jalr  zero, ra, 0
    decode_instruction(0xFF010113); // addi  sp, sp, -16
    decode_instruction(0x00112623); // sw    ra, 12(sp)
    decode_instruction(0x00000013); // addi  zero, zero, 0 (nop)
    decode_instruction(0x0000006F); // jal   zero, 0
    decode_instruction(0x00A02223); // sw    a0, 4(zero)
    decode_instruction(0x00C0006F); // jal   zero, 12
    decode_instruction(0x00A5A663); // beq   a1, a0, +12
    decode_instruction(0x00000097); // auipc ra, 0
    decode_instruction(0x00050513); // addi  a0, a0, 0
    decode_instruction(0xFFDFF06F); // jal   zero, -4

    decode_instruction(0x0007B783); // ld    a5, 0(a5)
    decode_instruction(0x00F7B023); // sd    a5, 0(a5)
    decode_instruction(0x00A5053B); // addw  a0, a0, a0
    decode_instruction(0x40B5053B); // subw  a0, a0, a1
    decode_instruction(0x0027979B); // slliw a5, a5, 2

    decode_instruction(0x02A50533); // mul    a0, a0, a0
    decode_instruction(0x02C58733); // mul    a4, a1, a2
    decode_instruction(0x02B547B3); // div    a5, a0, a1
    decode_instruction(0x02B567B3); // rem    a5, a0, a1
    decode_instruction(0x02A5053B); // mulw   a0, a0, a0
    decode_instruction(0x02B5473B); // divw   a4, a0, a1
    decode_instruction(0x02B5673B); // remw   a4, a0, a1
    decode_instruction(0x02A51533); // mulh   a0, a0, a0
    decode_instruction(0x02B5F7B3); // remu   a5, a1, a1

    return 0;
}
