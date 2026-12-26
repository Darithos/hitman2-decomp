// ZOnScreenDisplay vtable slot 127 (scalar deleting destructor) -- 0x00561950 -- run the destructor body 0x00561970; when bit 0 of the flag argument is set, free the object (0x0043EE40).
//
//   ZOnScreenDisplay* __thiscall ZOnScreenDisplay_vf127(ZOnScreenDisplay* this, uint32_t flags);   // RET 4; EAX = this (ALWAYS: `mov eax,esi`)
//
// 0x00561970(this)                    (__thiscall, no stack args, plain RET: the destructor body; its EAX is overwritten below)
// if (flags & 1) 0x0043EE40(this)     (__cdecl, one stack argument popped by the caller (`add esp,4`): hands the memory back to the allocator; result ignored)
// return this
// Only bit 0 of `flags` is tested (`test byte ptr [esp+8],1`). Verified in the function lab (tests/lab/ZOnScreenDisplay_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZOnScreenDisplay_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00561970, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
