// ZFRAME constructor -- 0x004C0E50 -- runs the base-class constructor 0x004B9320 (ZWINOBJ_ctor) with the same three arguments, then installs the ZFRAME vtable 0x006513E8 and stores 8 at +0xBC.
//
//   ZFRAME* __thiscall ZFRAME_ctor(ZFRAME* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS: `mov eax,esi`)
//
// 1. callThis(0x004B9320, this, a1, a2, a3)      (base ctor, __thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// 2. *(uint32_t*)this = 0x006513E8               (written AFTER the base call, so it overwrites the vtable the base ctor stored)
// 3. *(uint32_t*)(this + 0xBC) = 8
// 4. EAX = this (ESI = ECX at entry); the base ctor's result does not reach EAX.
// Verified in the function lab (tests/lab/ZFRAME_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFRAME_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004B9320, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x006513E8u);
    wr<uint32_t>(self, 0xBC, 8u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
