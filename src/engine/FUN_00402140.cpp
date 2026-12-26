// FUN_00402140 -- 0x00402140 -- scalar deleting destructor (slot 0 of the vtable at 0x0063B380 (data reference 0x0063B380)): run the destructor body 0x005B1B00 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_00402140(void* this, uint32_t flags);   // RET 4; vtable-only (no direct caller), ECX read first; EAX = this (`mov eax,esi`, all of EAX, on both paths)
//
//   0x005B1B00(this);                                // a one-instruction body `mov [ecx],0x0063B380 ; ret`: __thiscall, no stack argument, plain RET (its result is dead)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00402140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00402140(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005B1B00, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
