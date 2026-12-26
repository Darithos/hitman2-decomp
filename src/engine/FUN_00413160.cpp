// FUN_00413160 -- 0x00413160 (vtable slot 10 of the class at 0x0063BD00) -- `if (a1 == 1) { v = this[0xBE]; *out = v; return v; } *out = 0; return <entry EAX>`.
//
//   uint32_t __thiscall FUN_00413160(void* this, uint32_t a1, uint32_t* out);  // RET 8
//
// EAX: a1 == 1 -> the dword loaded from this+0xBE (the read happens BEFORE the store through `out`, they may alias); otherwise EAX is never written: the CALLER's EAX (`entryEax`).
// Verified in the function lab (tests/lab/FUN_00413160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413160(void* self, uint32_t entryEax, uint32_t a1, void* out) {
    if (a1 == 1u) {
        const uint32_t v = h2::rd<uint32_t>(self, 0xBE);
        h2::wr<uint32_t>(out, 0, v);
        return v;
    }
    h2::wr<uint32_t>(out, 0, 0u);
    return entryEax;
}

} // namespace h2::impl
