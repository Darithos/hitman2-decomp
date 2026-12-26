// ZMaterialDesc vtable slot 127 -- 0x004457F0 -- destructor with a "delete" flag (scalar deleting destructor).
//
//   ZMaterialDesc* __thiscall ZMaterialDesc_vf127(ZMaterialDesc* this, uint32_t flags);   // RET 4; EAX = this (ALWAYS: `mov eax,esi`, neither callee result reaches EAX)
//
// 1. callThis(0x00445810, this)       -- the destructor body (`mov [ecx],vtable; jmp 0x00455150` stub chain; __thiscall, no stack args, plain RET); result ignored
// 2. if (flags & 1)                   -- the original tests only the byte at the stack argument: `test byte ptr [esp+8],1`
//        callCdecl(0x0043EE40, this)  -- operator-delete style free (cdecl: the caller pops its one argument: `add esp,4`); result ignored
// 3. return this
// Verified in the function lab (tests/lab/ZMaterialDesc_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMaterialDesc_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00445810, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
