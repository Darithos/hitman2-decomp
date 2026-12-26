// FUN_0046d280 -- 0x0046D280 -- scalar deleting destructor of a stream class (referenced only from the vtable at 0x00648118): run the destructor body 0x005DE610 and, when bit 0 of the
// flag argument is set, free the object with 0x004029D0 (operator delete). Returns this.
//
//   void* __thiscall FUN_0046d280(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x005DE610(this);                  // __thiscall, no stack argument, plain RET (RET 0, reads ECX first); its result is dead
//   if (flags & 1) 0x004029D0(this);   // __cdecl (plain RET, `add esp,4` after the call, reads no ECX), one stack argument; its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/FUN_0046d280.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0046d280(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005DE610, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
