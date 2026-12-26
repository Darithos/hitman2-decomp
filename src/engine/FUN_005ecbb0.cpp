// FUN_005ecbb0 -- 0x005ECBB0 -- scalar deleting destructor (slot 18 of the sound classes with vtables 0x00661730 ...): run the destructor body 0x005ECC40 and, when bit 0 of the flag
// argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_005ecbb0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005ECC40(this);                                 // __thiscall, no stack argument, plain RET (it stores a vtable pointer and tail-jumps to 0x005F98D0; its result is not used)
//   if (flags & 1) 0x005F4400(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Callers: vtable slot only (0x00661778, no direct caller). Convention from the asm (`RET 4`, ECX = this moved to ESI before the first call).
// Verified in the function lab (tests/lab/FUN_005ecbb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005ecbb0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005ECC40, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
