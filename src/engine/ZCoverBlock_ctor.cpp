// ZCoverBlock constructor -- 0x0050F340 -- runs the base-class constructor 0x0050E850 (ZWaypointCover_ctor) with the same three arguments, then installs the ZCoverBlock vtable 0x00658308 and clears the dword at +0x21.
//
//   ZCoverBlock* __thiscall ZCoverBlock_ctor(ZCoverBlock* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS: `mov eax,esi`)
//
// 1. callThis(0x0050E850, this, a1, a2, a3)      (base ctor, __thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// 2. *(uint32_t*)this = 0x00658308               (written AFTER the base call, so it overwrites the vtable the base ctor stored)
// 3. *(uint32_t*)(this + 0x21) = 0               (UNALIGNED dword store: bytes +0x21..+0x24)
// 4. EAX = this (ESI = ECX at entry); the base ctor's result does not reach EAX.
// Verified in the function lab (tests/lab/ZCoverBlock_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCoverBlock_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0050E850, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00658308u);
    wr<uint32_t>(self, 0x21, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
