#pragma once

#include <cstdint>
#include "instr.hpp"

/// @brief A 32-bit instruction broken down into usable parts.
struct Decoded {
    /// @brief The validated ISA operation.
    ValidInstruction op;
    /// @brief The destination register index.
    uint8_t rd;
    /// @brief The first source register index.
    uint8_t rs1;
    /// @brief The second source register index.
    uint8_t rs2;
    /// @brief The control and status register address.
    uint16_t csr;
    /// @brief The decoded immediate value.
    uint64_t imm;

    /// @brief The raw 32-bit instruction this was built from.
    uint32_t raw;
};
