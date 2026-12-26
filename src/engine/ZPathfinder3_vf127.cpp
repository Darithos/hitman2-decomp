// ZPathfinder3 vtable slot 127 -- 0x0059A850 -- destructor with a "delete" flag (scalar deleting destructor).
//
//   ZPathfinder3* __thiscall ZPathfinder3_vf127(ZPathfinder3* this, uint32_t flags);        // RET 4; EAX = this (the argument pointer, ALWAYS, also after the free)
//
// 1. callThis(0x0059A870, this)       -- the destructor body (__thiscall, no stack args, plain RET; it has an SEH frame); result ignored
// 2. if (flags & 1)                   -- the original tests only the byte at the stack argument: `test byte ptr [esp+8],1`
//        callCdecl(0x0043EE40, this)  -- operator-delete style free (cdecl: the caller pops its one argument: `add esp,4`); result ignored
// 3. EAX = this (`mov eax,esi`, ESI = ECX at entry); neither callee result reaches EAX
// Verified in the function lab (tests/lab/ZPathfinder3_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0059A870, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
