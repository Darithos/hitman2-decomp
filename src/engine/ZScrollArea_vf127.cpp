// ZScrollArea vtable slot 127 -- 0x004C1950 -- scalar deleting destructor: run the destructor body 0x004C1970, then free `this` when bit 0 of the flag argument is set.
//
//   ZScrollArea* __thiscall ZScrollArea_vf127(ZScrollArea* this, uint32_t flags);   // RET 4; EAX = this (ALWAYS, on both paths)
//
// 0x004C1970(this)                       (__thiscall, no stack args, plain RET; the destructor body; result ignored)
// if (flags & 1) 0x0043EE40(this)        (__cdecl, one stack argument, plain RET: the caller pops it with `add esp,4`; frees the block; result ignored)
// return this;                           (`mov eax,esi` is the last write to EAX on both paths, so neither callee's EAX reaches the caller)
// Only the LOW BYTE of the flag is tested (`test byte ptr [esp+8],1`), which for bit 0 is the same as testing the dword.
// Verified in the function lab (tests/lab/ZScrollArea_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZScrollArea_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004C1970, self);
    if ((flags & 1u) != 0) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
