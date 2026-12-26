// ZBreath constructor -- 0x0042D180 -- base-construct (0x0042CEE0), clear the +0x24 field and the 16 dwords of the 8 slots at +0x48 (stride 0x20), install the ZBreath vtable.
//
//   ZBreath* __thiscall ZBreath_ctor(ZBreath* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (the object pointer, ALWAYS)
//
// 0x0042CEE0(this, a1, a2, a3)           (__thiscall, 3 stack args, RET 12; the ZSTDOBJ base constructor; the arguments are passed on unchanged, in the same order;
//                                         its result is ignored: `mov eax, esi` overwrites EAX at the end)
// this[0x24] = 0
// for k in 0..7:  this[0x48 + 0x20*k] = 0;  this[0x4C + 0x20*k] = 0                     (the two dwords at the start of each 0x20-byte slot; the other dwords are NOT touched)
// this[0x00] = 0x0063FA78                (the ZBreath vtable)
// return this;
//
// All stores come AFTER the base constructor (which may write the same bytes). Highest byte written: 0x4C + 0x20*7 + 3 = 0x12F.
// Verified in the function lab (tests/lab/ZBreath_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBreath_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<void>(0x0042CEE0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x24, 0u);
    for (uintptr_t k = 0; k < 8; ++k) {
        wr<uint32_t>(self, 0x48 + 0x20 * k, 0u);
        wr<uint32_t>(self, 0x4C + 0x20 * k, 0u);
    }
    wr<uint32_t>(self, 0x00, 0x0063FA78u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
