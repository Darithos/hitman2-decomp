// ZMoveOnSpline::vf127 -- 0x00592090 -- scalar deleting destructor: run the destructor body, then free the object when bit 0 of the flags is set.
//
//   ZMoveOnSpline* __thiscall ZMoveOnSpline_vf127(ZMoveOnSpline* this, uint32_t flags);   // RET 4; EAX = this (ALWAYS, also after the free)
//
// 0x005924B0(this)                       (__thiscall, no stack args: the destructor body; it has its own SEH frame, its result is ignored)
// if (flags & 1) 0x0043EE40(this)        (__cdecl, one stack arg, the caller pops it: the engine allocator's free)
// return this;
//
// Only bit 0 of the low byte is tested (`test byte ptr [esp+8], 1`). The results of both callees are ignored: `mov eax, esi` overwrites EAX.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x005924B0, self);
    if (flags & 1u) h2::callCdecl<void>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
