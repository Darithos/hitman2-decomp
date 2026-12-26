// ZHM2MovementDialog_dtor_ZHM2MovementDialog -- 0x0052C250 -- scalar deleting destructor of ZHM2MovementDialog (a vtable slot): run the destructor body (the thunk 0x0052C270, which jumps to
// 0x00458460) and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZHM2MovementDialog_dtor_ZHM2MovementDialog(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0052C270(this);                                 // __thiscall (ECX = this, never overwritten), no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZHM2MovementDialog_dtor_ZHM2MovementDialog.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHM2MovementDialog_dtor_ZHM2MovementDialog(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0052C270, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
