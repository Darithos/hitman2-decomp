// ZDebugGeom vtable slot 127 -- 0x00439E30 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flags is set.
//
//   ZDebugGeom* __thiscall ZDebugGeom_vf127(ZDebugGeom* this, uint32_t flags);        // RET 4; EAX = this (the argument pointer, ALWAYS, also after the free)
//
// 0x00439E50(this)                       (__thiscall, no stack args: sets the vtable to 0x00640C80, deletes the owned objects at +0x1C/+0x20/+0x24, then the base destructor 0x0043BB50; plain RET, SEH frame)
// if (flags & 1) 0x0043EE40(this)        (__cdecl, one stack arg, the caller pops it: the "operator delete" of the engine allocator)
// return this;
//
// Only bit 0 of the flags is tested (`test byte ptr [esp+8], 1`). The results of both callees are ignored: `mov eax, esi` overwrites EAX.
// Verified in the function lab (tests/lab/ZDebugGeom_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZDebugGeom_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00439E50, self);
    if (flags & 1u) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
