// FUN_005de520 -- 0x005DE520 -- scalar deleting destructor of the 0x1D-byte node's embedded member: run the destructor body 0x005D6260 and, when bit 0 of the flag argument is set, free the
// object. Returns this.
//
//   void* __thiscall FUN_005de520(void* this, uint32_t flags);       // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005D6260(this);                              // __thiscall, no stack argument, plain RET (result dead)
//   if (flags & 1) 0x005F4400(this);               // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); result dead
//   return this;
//
// Caller (direct): 0x005DC2EA in FUN_005dc2a0 (`push 0 ; lea ecx,[esi+0xD] ; call`).
// Verified in the function lab (tests/lab/FUN_005de520.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005de520(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005D6260, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
