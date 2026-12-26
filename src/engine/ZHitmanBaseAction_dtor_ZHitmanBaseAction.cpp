// ZHitmanBaseAction_dtor_ZHitmanBaseAction -- 0x00527EE0 -- scalar deleting destructor of ZHitmanBaseAction (vtable 0x00659600): run the base destructor body 0x00526B80 and, when bit 0 of the flag
// argument is set, free the object. Returns this.
//
//   void* __thiscall ZHitmanBaseAction_dtor_ZHitmanBaseAction(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00526B80(this);                                 // __thiscall, no stack argument, plain RET (`mov [ecx],0x0064B380 ; ret`); its result is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// The flag test is `test byte ptr [esp+8],1`: bit 0 only.
// Verified in the function lab (tests/lab/ZHitmanBaseAction_dtor_ZHitmanBaseAction.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanBaseAction_dtor_ZHitmanBaseAction(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
