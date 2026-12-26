// ZCTRLIKLNKOBJ constructor -- 0x0046F6F0 -- run the base constructor 0x00470000 with the same three arguments, then set the ZCTRLIKLNKOBJ vtable and its three fields.
//
//   ZCTRLIKLNKOBJ* __thiscall ZCTRLIKLNKOBJ_ctor(ZCTRLIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00470000(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x000 = 0x006481A0               (vtable)
// this->0x1F9 = 1                        (dword at an UNALIGNED offset)
// this->0x1FD = 0
// this->0x201 = 0x3F800000               (1.0f)
// The stores come AFTER the base constructor call (it writes the same dwords itself). `mov eax, esi` makes EAX = this on every path.
// Verified in the function lab (tests/lab/ZCTRLIKLNKOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCTRLIKLNKOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<void>(0x00470000, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x006481A0u);
    wr<uint32_t>(self, 0x1F9, 1u);
    wr<uint32_t>(self, 0x1FD, 0u);
    wr<uint32_t>(self, 0x201, 0x3F800000u);
    return self;
}

} // namespace h2::impl
