// FUN_005f1400 -- 0x005F1400 -- scalar deleting destructor (slot 0 of the sound-engine class with vtable 0x00661B58): run the destructor body 0x005F1490 and, when bit 0 of the flag
// argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_005f1400(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005F1490(this);                                 // __thiscall, no stack argument, plain RET (`mov [ecx],0x661B58 ; jmp 0x005ECC40`; its result is not used)
//   if (flags & 1) 0x005F4400(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Reference: only the vtable slot 0 (0x00661BA0). Same shape as FUN_00410cb0 / FUN_005f13a0.
// Verified in the function lab (tests/lab/FUN_005f1400.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f1400(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005F1490, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
