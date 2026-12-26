// ZPathfinder3 vtable slot 132 -- 0x0059B0E0 -- destructor with a "delete" flag (scalar deleting destructor); its body 0x0059B150 installs the vtable 0x0065E8C0 in the object and frees its members.
//
//   void* __thiscall ZPathfinder3_vf132(void* this, uint32_t flags);        // RET 4; EAX = this (the argument pointer, ALWAYS, also after the free)
//
// 1. callThis(0x0059B150, this)       -- the destructor body (__thiscall, no stack args, plain RET); result ignored
// 2. if (flags & 1)                   -- the original tests only the byte at the stack argument: `test byte ptr [esp+8],1`
//        callCdecl(0x004029D0, this)  -- free routine (cdecl: the caller pops its one argument: `add esp,4`); result ignored
// 3. EAX = this (`mov eax,esi`, ESI = ECX at entry); neither callee result reaches EAX
// Verified in the function lab (tests/lab/ZPathfinder3_vf132.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf132(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0059B150, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
