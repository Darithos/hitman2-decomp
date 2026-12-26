// ZWinGfxHandler constructor -- 0x004BBF90 -- runs the base-class (ZWINGROUP) constructor 0x004B9010 with the same three arguments, then installs the vtable.
//
//   ZWinGfxHandler* __thiscall ZWinGfxHandler_ctor(ZWinGfxHandler* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x004B9010, this, a1, a2, a3)      (base ctor, RET 12; its result is ignored)
// 2. *(uint32_t*)this = 0x0064F928;              (the vtable store comes AFTER the base call)
// 3. EAX = this (ESI = ECX at entry; `mov eax,esi` after the store)
// Verified in the function lab (tests/lab/ZWinGfxHandler_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWinGfxHandler_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004B9010, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x0064F928u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
