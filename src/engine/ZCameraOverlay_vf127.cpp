// ZCameraOverlay vtable slot 127 -- 0x00447F90 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flags is set.
//
//   ZCameraOverlay* __thiscall ZCameraOverlay_vf127(ZCameraOverlay* this, uint32_t flags);        // RET 4; EAX = this (the argument pointer, ALWAYS, also after the free)
//
// 0x00447FB0(this)                       (__thiscall, no stack args: the destructor body; its result is ignored)
// if (flags & 1) 0x0043EE40(this)        (__cdecl, one stack arg, the caller pops it: the "operator delete" of the engine allocator; result ignored)
// return this;
//
// Only bit 0 of the flags is tested (`test byte ptr [esp+8], 1`). `mov eax, esi` overwrites EAX after both calls, so no callee result reaches EAX.
// Verified in the function lab (tests/lab/ZCameraOverlay_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCameraOverlay_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00447FB0, self);
    if (flags & 1u) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
