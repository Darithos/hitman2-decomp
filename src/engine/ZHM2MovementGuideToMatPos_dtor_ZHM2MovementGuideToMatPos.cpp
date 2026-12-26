// ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos -- 0x0052B930 -- scalar deleting destructor of ZHM2MovementGuideToMatPos (a vtable slot): run the destructor body 0x0052B950 and,
// when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0052B950(this);                                 // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHM2MovementGuideToMatPos_dtor_ZHM2MovementGuideToMatPos(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0052B950, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
