// ZActionPickupItem_dtor_ZActionPickupItem -- 0x004851E0 -- scalar deleting destructor of ZActionPickupItem (slot 0 of the vtable 0x0064B3DC, its only reference): run the base-class destructor
// body ZLnkAction::~ZLnkAction (0x00526B80: `mov [ecx],0x0064B380 ; ret`) and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZActionPickupItem_dtor_ZActionPickupItem(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00526B80(this);                                 // __thiscall, no stack argument, plain RET; its result is dead
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// No direct caller (vtable slot only). The PS2 twin (~ZActionPickupItem) sets its vtable and calls ZLnkAction::~ZLnkAction: the same shape.
// Verified in the function lab (tests/lab/ZActionPickupItem_dtor_ZActionPickupItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZActionPickupItem_dtor_ZActionPickupItem(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
