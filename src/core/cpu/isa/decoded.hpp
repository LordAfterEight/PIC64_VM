#pragma once

#include <cstdint>
#include "instr.hpp"

/// A 32-bit instruction broken down into usable parts
struct Decoded {
    /// Can only ever be a validated ISA enum variant
    ValidInstruction op;
    uint8_t rd;
    uint8_t rs1;
    uint8_t rs2;
    uint16_t csr;
    uint64_t imm;

    /// The raw 32-bit instruction this was built from
    uint32_t raw;
};
