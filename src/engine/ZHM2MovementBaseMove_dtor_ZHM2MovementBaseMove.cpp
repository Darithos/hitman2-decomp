// ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove -- 0x00529320 -- scalar deleting destructor of ZHM2MovementBaseMove: run the destructor body 0x00529340 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00529340(this);                                 // FUN_00529340: __thiscall, no stack argument, plain RET (an 11-byte `mov [ecx],vtable ; jmp` thunk); its result is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// The flag test is `test byte ptr [esp+8],1`: bit 0 only.
// Verified in the function lab (tests/lab/ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHM2MovementBaseMove_dtor_ZHM2MovementBaseMove(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00529340, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
