// ZHM2BinocularCamera vtable slot 127 -- 0x004EED90 -- destructor with a "delete" flag (scalar deleting destructor).
//
//   ZHM2BinocularCamera* __thiscall ZHM2BinocularCamera_vf127(ZHM2BinocularCamera* this, uint32_t flags);   // RET 4; EAX = this
//
// 1. callThis(0x004F3410, this)       -- the destructor body (__thiscall, no stack args, plain RET: 0x004F3410 is `jmp 0x004300E0`, which stores the ZCAMERA vtable and jumps to 0x0043BB50); result ignored
// 2. if (flags & 1)                   -- the original tests only the byte at the stack argument: `test byte ptr [esp+8],1`
//        callCdecl(0x0043EE40, this)  -- operator-delete style free (cdecl: the caller pops its one argument); result ignored
// 3. EAX = this (ESI = ECX at entry); neither callee result reaches EAX
// Verified in the function lab (tests/lab/ZHM2BinocularCamera_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHM2BinocularCamera_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004F3410, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
