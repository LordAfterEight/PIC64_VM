#pragma once

/// RV64M instruction names (X-macro list for ValidInstruction)
#define RV64M_OpCodes \
    X(Mul) \
    X(Mulh) \
    X(Mulhsu) \
    X(Mulhu) \
    X(Div) \
    X(Divu) \
    X(Rem) \
    X(Remu) \
    X(Mulw) \
    X(Divw) \
    X(Divuw) \
    X(Remw) \
    X(Remuw)
