// CGfxHandlerHitman2 constructor -- 0x00533B40 -- runs the base-class (ZWinGfxHandler) constructor 0x004BBF90 with the same three arguments, clears +0xA4, installs the vtable.
//
//   CGfxHandlerHitman2* __thiscall CGfxHandlerHitman2_ctor(CGfxHandlerHitman2* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x004BBF90, this, a1, a2, a3)      (ZWinGfxHandler ctor, RET 12; its result is ignored)
// 2. *(uint32_t*)(this + 0xA4) = 0;  *(uint32_t*)this = 0x00659DD8;     (both stores come AFTER the base call, in this order)
// 3. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/CGfxHandlerHitman2_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CGfxHandlerHitman2_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004BBF90, self, a1, a2, a3);
    wr<uint32_t>(self, 0xA4, 0u);
    wr<uint32_t>(self, 0x00, 0x00659DD8u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
