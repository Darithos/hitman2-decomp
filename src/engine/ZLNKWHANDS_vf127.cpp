// ZLNKWHANDS vtable slot 127 -- 0x004806D0 -- scalar deleting destructor: run the destructor body, free the object when bit 0 of the flags is set.
//
//   ZLNKWHANDS* __thiscall ZLNKWHANDS_vf127(ZLNKWHANDS* this, uint32_t flags);   // RET 4; EAX = this
//
// 1. callThis(0x004806F0, this)       -- destructor body (`mov [ecx],0x64AE10 ; jmp 0x0046F760`; __thiscall, no stack args, plain RET); result ignored
// 2. if (flags & 1)                   -- the original tests only the byte at the stack argument: `test byte ptr [esp+8],1`
//        callCdecl(0x0043EE40, this)  -- operator-delete style free (cdecl: the caller pops its one argument); result ignored
// 3. EAX = this (ESI = ECX at entry); neither callee result reaches EAX
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004806F0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
