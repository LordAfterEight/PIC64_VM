#pragma once

#include <cstdint>
#include <format>
#include "decoded.hpp"
#include "runtime/logging.hpp"

/// @brief Extracts and sign-extends an I-type immediate.
/// @param instruction The raw instruction.
/// @return The decoded immediate.
inline int64_t imm_i(uint32_t instruction) {
    return static_cast<int32_t>(instruction) >> 20;
}

/// @brief Extracts and sign-extends an S-type immediate.
/// @param instruction The raw instruction.
/// @return The decoded immediate.
inline int64_t imm_s(uint32_t instruction) {
    const int32_t bits = static_cast<int32_t>(
        ((instruction >> 7) & 0x1F)
        | ((instruction >> 20) & 0xFE0)
    );
    return (bits << 20) >> 20;
}

/// @brief Extracts and sign-extends a B-type immediate.
/// @param instruction The raw instruction.
/// @return The decoded immediate.
inline int64_t imm_b(uint32_t instruction) {
    const int32_t bits = static_cast<int32_t>(
        ((instruction >> 7) & 0x1) << 11
        | ((instruction >> 8) & 0xF) << 1
        | ((instruction >> 25) & 0x3F) << 5
        | ((instruction >> 31) & 0x1) << 12
    );
    return (bits << 19) >> 19;
}

/// @brief Extracts and sign-extends a U-type immediate.
/// @param instruction The raw instruction.
/// @return The decoded immediate.
inline int64_t imm_u(uint32_t instruction) {
    return static_cast<int32_t>(instruction & 0xFFFFF000);
}

/// @brief Extracts and sign-extends a J-type immediate.
/// @param instruction The raw instruction.
/// @return The decoded immediate.
inline int64_t imm_j(uint32_t instruction) {
    const int32_t bits = static_cast<int32_t>(
        ((instruction >> 12) & 0xFF) << 12
        | ((instruction >> 20) & 0x1) << 11
        | ((instruction >> 21) & 0x3FF) << 1
        | ((instruction >> 31) & 0x1) << 20
    );
    return (bits << 11) >> 11;
}

/// @brief Extracts the immediate represented by an instruction.
/// @param instruction The raw instruction.
/// @return The decoded immediate, or zero when the instruction has no supported immediate.
inline uint64_t extract_immediate(uint32_t instruction) {
    const uint32_t major_opcode = instruction & 0x7F;
    const uint32_t funct3 = (instruction >> 12) & 0x7;
    int64_t value = 0;

    switch (major_opcode) {
        case 0x37:
        case 0x17:
            value = imm_u(instruction);
            break;
        case 0x6F:
            value = imm_j(instruction);
            break;
        case 0x63:
            value = imm_b(instruction);
            break;
        case 0x23:
            value = imm_s(instruction);
            break;
        case 0x03:
        case 0x13:
        case 0x67:
        case 0x1B:
            value = imm_i(instruction);
            break;
        case 0x73:
            if (funct3 == 0x5 || funct3 == 0x6 || funct3 == 0x7) {
                value = (instruction >> 15) & 0x1F;
            }
            break;
        default:
            value = 0;
            break;
    }

    return static_cast<uint64_t>(value);
}

/// @brief Identifies an instruction from its encoding.
/// @param instruction The raw instruction.
/// @return The recognized instruction, or ValidInstruction::Illegal.
inline ValidInstruction identify_instruction(uint32_t instruction) {
    const uint32_t major_opcode = instruction & 0x7F;
    const uint32_t funct3 = (instruction >> 12) & 0x7;
    const uint32_t funct7 = (instruction >> 25) & 0x7F;
    const uint32_t funct12 = (instruction >> 20) & 0xFFF;
    const uint32_t shift_kind = (instruction >> 26) & 0x3F;

    switch (major_opcode) {
        case 0x37: return ValidInstruction::Lui;
        case 0x17: return ValidInstruction::Auipc;
        case 0x6F: return ValidInstruction::Jal;

        case 0x67:
            if (funct3 == 0x0) return ValidInstruction::Jalr;
            return ValidInstruction::Illegal;

        case 0x63:
            switch (funct3) {
                case 0x0: return ValidInstruction::Beq;
                case 0x1: return ValidInstruction::Bne;
                case 0x4: return ValidInstruction::Blt;
                case 0x5: return ValidInstruction::Bge;
                case 0x6: return ValidInstruction::Bltu;
                case 0x7: return ValidInstruction::Bgeu;
                default:  return ValidInstruction::Illegal;
            }

        case 0x03:
            switch (funct3) {
                case 0x0: return ValidInstruction::Lb;
                case 0x1: return ValidInstruction::Lh;
                case 0x2: return ValidInstruction::Lw;
                case 0x3: return ValidInstruction::Ld;
                case 0x4: return ValidInstruction::Lbu;
                case 0x5: return ValidInstruction::Lhu;
                case 0x6: return ValidInstruction::Lwu;
                default:  return ValidInstruction::Illegal;
            }

        case 0x23:
            switch (funct3) {
                case 0x0: return ValidInstruction::Sb;
                case 0x1: return ValidInstruction::Sh;
                case 0x2: return ValidInstruction::Sw;
                case 0x3: return ValidInstruction::Sd;
                default:  return ValidInstruction::Illegal;
            }

        case 0x13:
            switch (funct3) {
                case 0x0: return ValidInstruction::Addi;
                case 0x1:
                    if (shift_kind == 0x00) return ValidInstruction::Slli;
                    return ValidInstruction::Illegal;
                case 0x2: return ValidInstruction::Slti;
                case 0x3: return ValidInstruction::Sltiu;
                case 0x4: return ValidInstruction::Xori;
                case 0x5:
                    if (shift_kind == 0x00) return ValidInstruction::Srli;
                    if (shift_kind == 0x10) return ValidInstruction::Srai;
                    return ValidInstruction::Illegal;
                case 0x6: return ValidInstruction::Ori;
                case 0x7: return ValidInstruction::Andi;
                default:  return ValidInstruction::Illegal;
            }

        case 0x33:
            if (funct7 == 0x00) {
                switch (funct3) {
                    case 0x0: return ValidInstruction::Add;
                    case 0x1: return ValidInstruction::Sll;
                    case 0x2: return ValidInstruction::Slt;
                    case 0x3: return ValidInstruction::Sltu;
                    case 0x4: return ValidInstruction::Xor;
                    case 0x5: return ValidInstruction::Srl;
                    case 0x6: return ValidInstruction::Or;
                    case 0x7: return ValidInstruction::And;
                    default:  return ValidInstruction::Illegal;
                }
            }
            if (funct7 == 0x20) {
                switch (funct3) {
                    case 0x0: return ValidInstruction::Sub;
                    case 0x5: return ValidInstruction::Sra;
                    default:  return ValidInstruction::Illegal;
                }
            }
            if (funct7 == 0x01) {
                switch (funct3) {
                    case 0x0: return ValidInstruction::Mul;
                    case 0x1: return ValidInstruction::Mulh;
                    case 0x2: return ValidInstruction::Mulhsu;
                    case 0x3: return ValidInstruction::Mulhu;
                    case 0x4: return ValidInstruction::Div;
                    case 0x5: return ValidInstruction::Divu;
                    case 0x6: return ValidInstruction::Rem;
                    case 0x7: return ValidInstruction::Remu;
                    default:  return ValidInstruction::Illegal;
                }
            }
            return ValidInstruction::Illegal;

        case 0x1B:
            switch (funct3) {
                case 0x0: return ValidInstruction::Addiw;
                case 0x1:
                    if (funct7 == 0x00) return ValidInstruction::Slliw;
                    return ValidInstruction::Illegal;
                case 0x5:
                    if (funct7 == 0x00) return ValidInstruction::Srliw;
                    if (funct7 == 0x20) return ValidInstruction::Sraiw;
                    return ValidInstruction::Illegal;
                default: return ValidInstruction::Illegal;
            }

        case 0x3B:
            if (funct7 == 0x00) {
                switch (funct3) {
                    case 0x0: return ValidInstruction::Addw;
                    case 0x1: return ValidInstruction::Sllw;
                    case 0x5: return ValidInstruction::Srlw;
                    default:  return ValidInstruction::Illegal;
                }
            }
            if (funct7 == 0x20) {
                switch (funct3) {
                    case 0x0: return ValidInstruction::Subw;
                    case 0x5: return ValidInstruction::Sraw;
                    default:  return ValidInstruction::Illegal;
                }
            }
            if (funct7 == 0x01) {
                switch (funct3) {
                    case 0x0: return ValidInstruction::Mulw;
                    case 0x4: return ValidInstruction::Divw;
                    case 0x5: return ValidInstruction::Divuw;
                    case 0x6: return ValidInstruction::Remw;
                    case 0x7: return ValidInstruction::Remuw;
                    default:  return ValidInstruction::Illegal;
                }
            }
            return ValidInstruction::Illegal;

        case 0x0F:
            switch (funct3) {
                case 0x0: return ValidInstruction::Fence;
                case 0x1: return ValidInstruction::Fence_i;
                default:  return ValidInstruction::Illegal;
            }

        case 0x73:
            switch (funct3) {
                case 0x0:
                    switch (funct12) {
                        case 0x000: return ValidInstruction::Ecall;
                        case 0x001: return ValidInstruction::Ebreak;
                        case 0x002: return ValidInstruction::Uret;
                        case 0x102: return ValidInstruction::Sret;
                        case 0x302: return ValidInstruction::Mret;
                        case 0x105: return ValidInstruction::Wfi;
                        default:
                            if (funct7 == 0x09) return ValidInstruction::Sfence_vma;
                            return ValidInstruction::Illegal;
                    }
                case 0x1: return ValidInstruction::Csrrw;
                case 0x2: return ValidInstruction::Csrrs;
                case 0x3: return ValidInstruction::Csrrc;
                case 0x5: return ValidInstruction::Csrrwi;
                case 0x6: return ValidInstruction::Csrrsi;
                case 0x7: return ValidInstruction::Csrrci;
                default:  return ValidInstruction::Illegal;
            }

        default:
            return ValidInstruction::Illegal;
    }
}

/// @brief Decodes a raw instruction into its component fields.
/// @param instruction The raw instruction.
/// @param print_decoding Whether to print successfully decoded fields.
/// @return The decoded instruction fields.
inline Decoded decode_instruction(uint32_t instruction, bool print_decoding = true) {
    Decoded decoded{};
    decoded.raw = instruction;
    decoded.rd = static_cast<uint8_t>((instruction >> 7) & 0x1F);
    decoded.rs1 = static_cast<uint8_t>((instruction >> 15) & 0x1F);
    decoded.rs2 = static_cast<uint8_t>((instruction >> 20) & 0x1F);
    decoded.csr = static_cast<uint16_t>((instruction >> 20) & 0xFFF);
    decoded.imm = extract_immediate(instruction);
    decoded.op = identify_instruction(instruction);

    if (decoded.op == ValidInstruction::Illegal) {
        error(std::format("op:   {}\n", name_of(decoded.op)));
        error(std::format("rd:   {}\n", decoded.rd));
        error(std::format("rs1:  {}\n", decoded.rs1));
        error(std::format("rs2:  {}\n", decoded.rs2));
        error(std::format("csr:  0x{:03X}\n", decoded.csr));
        error(std::format("imm:  0x{:016X}\n", decoded.imm));
    } else if (print_decoding) {
        trace("Decoder", std::format("op:   {}\n", name_of(decoded.op)));
        trace("Decoder", std::format("rd:   {}\n", decoded.rd));
        trace("Decoder", std::format("rs1:  {}\n", decoded.rs1));
        trace("Decoder", std::format("rs2:  {}\n", decoded.rs2));
        trace("Decoder", std::format("csr:  0x{:03X}\n", decoded.csr));
        trace("Decoder", std::format("imm:  0x{:016X}\n", decoded.imm));
    }

    return decoded;
}
