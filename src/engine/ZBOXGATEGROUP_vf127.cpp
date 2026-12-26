// ZBOXGATEGROUP vtable slot 127 -- 0x0042F690 -- destructor with a "delete" flag (scalar deleting destructor).
//
//   ZBOXGATEGROUP* __thiscall ZBOXGATEGROUP_vf127(ZBOXGATEGROUP* this, uint32_t flags);   // RET 4; EAX = this
//
// 1. callThis(0x0042F6B0, this)       -- the destructor body (a `mov [ecx],0x640300 ; jmp 0x0043F030` stub; __thiscall, no stack args, plain RET); result ignored
// 2. if (flags & 1)                   -- the original tests only the byte at the stack argument: `test byte ptr [esp+8],1`
//        callCdecl(0x0043EE40, this)  -- operator-delete style free (cdecl: the caller pops its one argument); result ignored
// 3. EAX = this (ESI = ECX at entry); neither callee result reaches EAX
// Verified in the function lab (tests/lab/ZBOXGATEGROUP_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBOXGATEGROUP_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0042F6B0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
