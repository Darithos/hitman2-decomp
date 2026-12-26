// ZMovementGuide_dtor_ZMovementGuide -- 0x004594F0 -- scalar deleting destructor (vtable slot 1 of ZMovementGuide, vtable 0x00646758): run the destructor body 0x00459510 and, when bit 0
// of the flag argument is set, free the object. Returns this. (Referenced only from the vtable, data ref 0x0064675C.)
//
//   void* __thiscall ZMovementGuide_dtor_ZMovementGuide(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00459510(this);                                 // __thiscall, no stack argument, plain RET (`mov [ecx],0x646758 ; jmp 0x458790`); its result is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop; reads no ECX); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZMovementGuide_dtor_ZMovementGuide.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZMovementGuide_dtor_ZMovementGuide(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00459510, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
