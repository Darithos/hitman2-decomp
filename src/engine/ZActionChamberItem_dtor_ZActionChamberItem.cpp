// ZActionChamberItem_dtor_ZActionChamberItem -- 0x00485C70 -- scalar deleting destructor of ZActionChamberItem (referenced only from the vtable slot at 0x0064B460): run the base-class
// destructor body 0x00526B80 (sets the vtable pointer to 0x0064B380) and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZActionChamberItem_dtor_ZActionChamberItem(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00526B80(this);                                 // __thiscall, no stack argument, plain RET (`mov [ecx],0x64B380 ; ret`; it never writes EAX, its result is dead)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1`, `ret 4`). The PS2 twin (~ZActionChamberItem calling ~ZLnkAction) agrees.
// Verified in the function lab (tests/lab/ZActionChamberItem_dtor_ZActionChamberItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZActionChamberItem_dtor_ZActionChamberItem(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
