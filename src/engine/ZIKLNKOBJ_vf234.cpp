// ZIKLNKOBJ vtable slot 234 -- 0x00470570 -- initialise a 4-dword record from a 2-valued selector.
//
//   uint32_t* __thiscall ZIKLNKOBJ_vf234(ZIKLNKOBJ* this, uint32_t* rec, int32_t kind);   // RET 8; `this` is not used; RETURNS rec (EAX = the argument)
//
// kind == 2: rec = { 0x00472230, 0, 0, 0 }; otherwise rec = { 0, 0, 0, 0xFFFFFFFF }. Stored in the order +0, +4, +8, +0xC.
// The original leaves `rec` in EAX and callers use it (FUN_0046faa0 dereferences it, ZHITMAN2_vf234 copies from it): declared void here at first, the game
// crashed on the first level load (null EAX). tools/audit_eax.py looks for the same mistake in the other reimplementations.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf234.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZIKLNKOBJ_vf234(void* /*self*/, void* /*edx*/, void* rec, int32_t kind) {
    const bool two = (kind == 2);
    wr<uint32_t>(rec, 0x0, two ? 0x00472230u : 0u);
    wr<uint32_t>(rec, 0x4, 0);
    wr<uint32_t>(rec, 0x8, 0);
    wr<uint32_t>(rec, 0xC, two ? 0u : 0xFFFFFFFFu);
    return rec;
}

} // namespace h2::impl
