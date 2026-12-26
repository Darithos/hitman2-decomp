// ZActionPutItem_dtor_ZActionPutItem -- 0x00484EA0 -- scalar deleting destructor of ZActionPutItem (referenced only from a vtable slot, data ref 0x0064B3BC): run the destructor body 0x00526B80 and,
// when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZActionPutItem_dtor_ZActionPutItem(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00526B80(this);                                 // __thiscall, no stack argument, plain RET (`mov [ecx],0x0064B380 ; ret`, 7 bytes); its result is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZActionPutItem_dtor_ZActionPutItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZActionPutItem_dtor_ZActionPutItem(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
