// ZMovementBaseMove::~ZMovementBaseMove -- 0x00458770 -- scalar deleting destructor (vtable 0x006466E8, slot 1): run the destructor body 0x00458790 and, when bit 0 of the flag argument is set,
// free the object. Returns this.
//
//   void* __thiscall ZMovementBaseMove_dtor(void* this, uint32_t flags);   // RET 4 (vtable-only, no direct caller); EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00458790(this);                       // __thiscall, no stack argument, plain RET (`mov [ecx],0x6466E8 ; jmp 0x00457C00`: ECX read, EAX not written: its result is not used here)
//   if (flags & 1) 0x004029D0(this);        // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZMovementBaseMove_dtor_ZMovementBaseMove.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZMovementBaseMove_dtor_ZMovementBaseMove(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00458790, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
