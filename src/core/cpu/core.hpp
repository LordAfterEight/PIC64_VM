#pragma once

#include <string>
#include <format>
#include "runtime/bus.hpp"
#include "register.hpp"
#include "isa/decode.hpp"
#include "isa/instr.hpp"

/// @brief Errors reported while executing a core tick.
enum CoreError {
    None,
    InvalidInstruction
};

/// @brief A single processor core connected to the system bus.
class Core {
    std::string name;
    Bus* bus;
    uint8_t idx;
    bool print_decoding;

    uint64_t pc = 0;

    public:
        /// @brief The core's 32 general-purpose registers.
        Register<uint64_t> registers[32];

        /// @brief Constructs a processor core.
        /// @param bus The system bus used by the core.
        /// @param idx The core index.
        /// @param print_decoding Whether to print successfully decoded fields.
        Core(Bus* bus, uint8_t idx, bool print_decoding = true) {
            this->name = std::format("RV64GC:{}", idx);
            this->bus = bus;
            this->idx = idx;
            this->print_decoding = print_decoding;
            for (int i = 0; i < 32; i++) {
                registers[i].set_name(std::format("{} x{}", this->name, i));
            }
            info(std::format("Instantiated RV64GC core {}\n", idx));
        }

        /// @brief Enables or disables successful-decoding output.
        /// @param enabled Whether successfully decoded fields should print.
        void set_decode_printing(bool enabled) {
            this->print_decoding = enabled;
        }

        /// @brief Gets the core name.
        /// @return The core name.
        std::string get_name() {
            return this->name;
        }

        /// @brief Gets the core index.
        /// @return The core index.
        uint8_t get_idx() {
            return this->idx;
        }

        /// @brief Executes one core tick.
        /// @return The result of the tick.
        CoreError tick() {
            uint32_t raw = this->bus->load_u32(this->pc);
            Decoded dec = decode_instruction(raw, this->print_decoding);

            switch (dec.op) {
                case ValidInstruction::Add: {
                    this->registers[dec.rd].set_value(this->registers[dec.rs1].get_value() + this->registers[dec.rs2].get_value());
                    trace(this->name, std::format("ADD rd, rs1, rs2         | RES: {}\n", this->registers[dec.rd].get_value()));
                }
                default:
                    return CoreError::InvalidInstruction;
            }
            return CoreError::None;
        }

        CoreError thread_func() {
            for (;;) {
                CoreError res = this->tick();
                if (res == CoreError::None) continue;
                return res;
            }
        }
};
