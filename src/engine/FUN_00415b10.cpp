// FUN_00415b10 -- 0x00415B10 -- store four stack arguments in the object at this+0x7A4, +0x7A8, +0x7AC, +0x7B0 (a setter of four dwords).
//
//   uint32_t __thiscall FUN_00415b10(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX = a3
//
// this+0x7A4 = a1; this+0x7A8 = a2; this+0x7AC = a3; this+0x7B0 = a4.
// Convention: __thiscall (ECX read before any write, RET 0x10; held in the vtable data at 0x0063BD80 / 0x0063BEC8, so no direct caller exists).
// EAX AT THE RET: the last value loaded into EAX is the third argument (`mov eax,[esp+0xC]`), so a3 is returned (callers may read it).
// Verified in the function lab (tests/lab/FUN_00415b10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00415b10(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::wr<uint32_t>(self, 0x7A4, a1);
    h2::wr<uint32_t>(self, 0x7A8, a2);
    h2::wr<uint32_t>(self, 0x7AC, a3);
    h2::wr<uint32_t>(self, 0x7B0, a4);
    return a3;
}

} // namespace h2::impl
