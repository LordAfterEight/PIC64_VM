#include <thread>

#include "core/cpu/cpu.hpp"
#include "runtime/bus.hpp"

/// @brief Coordinates the virtual machine's CPU and system bus.
class VM {
    CPU cpu;
    Bus bus;

    public:
        /// @brief Constructs the virtual machine
        /// @param memsize The memory size in bytes
        /// @param print_decoding Whether the cores should print successfully decoded fields.
        VM(size_t memsize, bool print_decoding = true) : bus(memsize), cpu(&bus, print_decoding) {
            this->bus.store_u32(0x0, 0x002081B3);

            for (Core& core : this->cpu.cores) {
                core.registers[1].set_value(20);
                core.registers[2].set_value(22);
            }
        }

        /// @brief Enables or disables successful-decoding output for one core.
        /// @tparam CoreIndex The compile-time core index.
        /// @param enabled Whether successfully decoded fields should print.
        template<size_t CoreIndex>
        void set_decode_printing(bool enabled) {
            static_assert(CoreIndex < CPU::CORE_COUNT, "Core index out of range");
            this->cpu.cores[CoreIndex].set_decode_printing(enabled);
        }

        /// @brief Starts the virtual machine.
        void start() {
            std::vector<std::thread> core_threads;
            for (Core& core : cpu.cores) {
                core_threads.emplace_back(
                    &Core::thread_func,
                    &core
                );
            }

            for (std::thread& thread : core_threads) {
                thread.join();
            }
        }
};