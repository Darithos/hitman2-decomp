// FUN_0055fc40 -- 0x0055FC40 -- stressmeter: store three constant float triples into this: +0xA6 = (15.0, 46.0, 0.0), +0xBE = (43.0, 53.0, 0.0), +0xB2 = (28.0, 51.0, 0.0)
// (raw dwords 0x41B80000 / 0x42380000 / 0, 0x422C0000 / 0x42540000 / 0, 0x41E00000 / 0x424C0000 / 0).
//
//   uint32_t __thiscall FUN_0055fc40(void* this);     // plain RET, no stack argument, no callee
//   EAX AT THE RET: 0 (`xor eax,eax` before the stores of the zero dwords).
// Store order is the original's (+0xA6, +0xAA, +0xAE, +0xBE, +0xC2, +0xC6, +0xB2, +0xB6, +0xBA). Verified in tests/lab/FUN_0055fc40.cpp.
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall FUN_0055fc40(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0xA6, 0x41B80000u);
    wr<uint32_t>(self, 0xAA, 0x42380000u);
    wr<uint32_t>(self, 0xAE, 0u);
    wr<uint32_t>(self, 0xBE, 0x422C0000u);
    wr<uint32_t>(self, 0xC2, 0x42540000u);
    wr<uint32_t>(self, 0xC6, 0u);
    wr<uint32_t>(self, 0xB2, 0x41E00000u);
    wr<uint32_t>(self, 0xB6, 0x424C0000u);
    wr<uint32_t>(self, 0xBA, 0u);
    return 0u;
}

} // namespace h2::impl
