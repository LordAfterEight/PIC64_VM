#pragma once

#include "core.hpp"
#include "runtime/bus.hpp"

/// @brief A four-core processor connected to the system bus.
class CPU {
    Bus* bus;

    public:
        /// @brief The number of processor cores.
        static constexpr size_t CORE_COUNT = 4;

        /// @brief The processor cores.
        Core cores[CORE_COUNT];

        /// @brief Constructs a processor.
        /// @param bus The system bus shared by the processor cores.
        /// @param print_decoding Whether the cores should print successfully decoded fields.
        CPU(Bus* bus, bool print_decoding = true)
            : cores{Core(bus, 0, print_decoding), Core(bus, 1, print_decoding), Core(bus, 2, print_decoding), Core(bus, 3, print_decoding)}
            , bus(bus)
        {}
};