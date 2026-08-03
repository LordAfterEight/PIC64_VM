#pragma once
#include "rv3264i.hpp"
#include "rv64i.hpp"
#include "rv64m.hpp"

/// @brief Instructions recognized by the decoder.
enum class ValidInstruction {
#define X(name) name,
    RV3264I_OpCodes
    RV64I_OpCodes
    RV64M_OpCodes
#undef X
    /// @brief An instruction encoding that is not recognized.
    Illegal,
};

/// @brief Gets the display name of an instruction.
/// @param instruction The instruction to name.
/// @return The instruction's display name.
inline const char* name_of(ValidInstruction instruction) {
    switch (instruction) {
#define X(name) case ValidInstruction::name: return #name;
        RV3264I_OpCodes
        RV64I_OpCodes
        RV64M_OpCodes
#undef X
        case ValidInstruction::Illegal: return "Illegal";
    }
    return "?";
}

