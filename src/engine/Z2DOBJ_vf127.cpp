// Z2DOBJ vtable slot 127 -- 0x0042C870 -- destructor with a "delete" flag (scalar deleting destructor).
//
//   Z2DOBJ* __thiscall Z2DOBJ_vf127(Z2DOBJ* this, uint32_t flags);   // RET 4; EAX = this
//
// 1. callThis(0x0042C890, this)       -- the destructor body (__thiscall, no stack args, plain RET; it stores the Z2DOBJ vtable and tail-jumps to 0x00455150); result ignored
// 2. if (flags & 1)                   -- the original tests only the byte at the stack argument: `test byte ptr [esp+8],1`
//        callCdecl(0x0043EE40, this)  -- operator-delete style free (cdecl: the caller pops its one argument); result ignored
// 3. EAX = this (ESI = ECX at entry); neither callee result reaches EAX
// Verified in the function lab (tests/lab/Z2DOBJ_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall Z2DOBJ_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0042C890, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
