// FUN_004cc9b0 -- 0x004CC9B0 -- scalar deleting destructor (vtable 0x00652C74 slot 4: 0x652C74 + 0x10 = 0x00652C84): run the destructor body 0x004CC9D0, free `this` when bit 0 of the flag is set.
//
//   void* __thiscall FUN_004cc9b0(void* this, uint32_t flags);       // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004CC9D0(this);                                  // __thiscall, no stack argument, plain RET (a tail jump to 0x005ADE90; its result is not used)
//   if (flags & 1) 0x004029D0(this);                   // operator delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Only bit 0 of the low byte of the flag argument is tested (`test byte [esp+8],1`).
// Verified in the function lab (tests/lab/FUN_004cc9b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cc9b0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004CC9D0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
