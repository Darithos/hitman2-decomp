// ZVehicle vtable slot 127 -- 0x005952D0 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flags is set.
//
//   ZVehicle* __thiscall ZVehicle_vf127(ZVehicle* this, uint32_t flags);        // RET 4; EAX = this (the argument pointer, ALWAYS, also after the free)
//
// 0x0058FBE0(this)                       (__thiscall, no stack args, RET 0; the destructor body: it has an SEH frame, three member destructor calls and the base destructor)
// if (flags & 1) 0x0043EE40(this)        (__cdecl, one stack arg, the caller pops it: the "operator delete" of the engine allocator)
// return this;
//
// Only bit 0 of the low byte of the flags is tested (`test byte ptr [esp+8], 1`). The results of both callees are ignored: `mov eax, esi` overwrites EAX.
// Verified in the function lab (tests/lab/ZVehicle_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZVehicle_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x0058FBE0, self);
    if (flags & 1u) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
