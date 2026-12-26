// ZMovementStand::~ZMovementStand -- 0x00458440 -- scalar deleting destructor (vtable 0x00646688, slot 1): run the destructor body 0x00458460 and, when bit 0 of the flag argument is set,
// free the object. Returns this.
//
//   void* __thiscall ZMovementStand_dtor(void* this, uint32_t flags);   // RET 4 (vtable-only, no direct caller); EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00458460(this);                       // __thiscall, no stack argument, plain RET (`mov [ecx],0x646688 ; jmp 0x00457C00`: ECX read, EAX not written: its result is not used here)
//   if (flags & 1) 0x004029D0(this);        // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZMovementStand_dtor_ZMovementStand.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZMovementStand_dtor_ZMovementStand(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00458460, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
