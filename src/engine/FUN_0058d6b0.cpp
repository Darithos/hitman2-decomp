// FUN_0058d6b0 -- 0x0058D6B0 -- scalar-deleting-destructor stub (zgeom_if.cpp, slot 0 of the vtable 0x0065DBD0 that the destructor body 0x0058D6D0 stores): run the destructor body
// 0x0058D6D0, free `this` when bit 0 of the argument is set, return this.
//
//   void* __thiscall FUN_0058d6b0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   callThis(0x0058D6D0, this);                    // destructor body (stores the vtable, tail-jumps to the base body 0x0058F3C0); __thiscall, no stack argument, plain RET; result ignored
//   if (flags & 1) delete(this);                   // 0x004029D0, __cdecl with one stack argument (the caller pops it: `add esp,4`); its result is ignored
//   return this;
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`).
// Verified in the function lab (tests/lab/FUN_0058d6b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0058d6b0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0058D6D0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
