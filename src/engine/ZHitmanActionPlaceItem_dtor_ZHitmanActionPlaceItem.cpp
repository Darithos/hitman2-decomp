// ZHitmanActionPlaceItem_dtor_ZHitmanActionPlaceItem -- 0x00525960 -- scalar deleting destructor (slot 0 of ZHitmanActionPlaceItem, vtable 0x0065935C, constructor FUN_00525920 0x00525920): run the base
// destructor body 0x00526B80 (ZLnkAction::~ZLnkAction: `mov [ecx],0x64B380 ; ret`) and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZHitmanActionPlaceItem_dtor_ZHitmanActionPlaceItem(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00526B80(this);                                  // __thiscall, no stack argument, plain RET (its result is not used: EAX is reloaded from ESI)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Convention from the asm (ECX moved to ESI, `test byte ptr [esp+8],1` = the flag argument, RET 4); only reached through the vtable (data xref 0x0065935C), so no direct caller.
// Verified in the function lab (tests/lab/ZHitmanActionPlaceItem_dtor_ZHitmanActionPlaceItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionPlaceItem_dtor_ZHitmanActionPlaceItem(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
