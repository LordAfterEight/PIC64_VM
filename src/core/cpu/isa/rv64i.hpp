#pragma once

/// RV64I-only instruction names (X-macro list for ValidInstruction)
#define RV64I_OpCodes \
    X(Addiw) \
    X(Slliw) \
    X(Srliw) \
    X(Sraiw) \
    X(Addw) \
    X(Subw) \
    X(Sllw) \
    X(Srlw) \
    X(Sraw) \
    X(Lwu) \
    X(Ld) \
    X(Sd)
