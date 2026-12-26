// ZActionGetItem_dtor_ZActionGetItem -- 0x00484B50 -- scalar deleting destructor of ZActionGetItem (referenced only from its vtable slot at 0x0064B364): run the destructor body 0x00526B80
// (which stores the base class's vtable pointer) and, when bit 0 of the flag argument is set, free the object with 0x004029D0 (operator delete). Returns this.
//
//   void* __thiscall ZActionGetItem_dtor_ZActionGetItem(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x00526B80(this);                  // __thiscall, no stack argument, plain RET (RET 0, reads ECX first: `mov [ecx],0x64B380 ; ret`); its result is dead
//   if (flags & 1) 0x004029D0(this);   // __cdecl (plain RET, `add esp,4` after the call, reads no ECX), one stack argument; its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`). The PS2 twin agrees
// (~ZActionGetItem: set the vtable, call ~ZLnkAction).
// Verified in the function lab (tests/lab/ZActionGetItem_dtor_ZActionGetItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZActionGetItem_dtor_ZActionGetItem(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
