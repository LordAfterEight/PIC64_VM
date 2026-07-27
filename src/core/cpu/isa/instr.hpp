#pragma once
#include "rv3264i.hpp"
#include "rv64i.hpp"
#include "rv64m.hpp"

enum class ValidInstruction {
#define X(name) name,
    RV3264I_OpCodes
    RV64I_OpCodes
    RV64M_OpCodes
#undef X
    Illegal,
};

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

