// CGfxHandlerHitman2 vtable slot 127 -- 0x00533B70 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flags is set.
//
//   CGfxHandlerHitman2* __thiscall CGfxHandlerHitman2_vf127(CGfxHandlerHitman2* this, uint32_t flags);   // RET 4; EAX = this (ALWAYS, also after the free)
//
// 0x00533B90(this)                       (__thiscall, no stack args: `mov [ecx],0x659dd8` then `jmp 0x004BBFE0`, the base destructor body)
// if (flags & 1) 0x0043EE40(this)        (__cdecl, one stack arg, the caller pops it with `add esp,4`: the "operator delete" of the engine allocator)
// return this;
//
// Only bit 0 of the flags is tested (`test byte ptr [esp+8], 1`). The results of both callees are ignored: `mov eax, esi` overwrites EAX.
// Verified in the function lab (tests/lab/CGfxHandlerHitman2_vf127.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CGfxHandlerHitman2_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00533B90, self);
    if (flags & 1u) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
