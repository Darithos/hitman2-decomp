// ZHitmanActionGuiAddItemInInventory_dtor_ZHitmanActionGuiAddItemInInventory -- 0x00527480 -- scalar deleting destructor of ZHitmanActionGuiAddItemInInventory: run the destructor body 0x00526B80 and, when bit 0 of the flag argument is set,
// free the object. Returns this.
//
//   void* __thiscall ZHitmanActionGuiAddItemInInventory_dtor_ZHitmanActionGuiAddItemInInventory(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00526B80(this);                                 // __thiscall, no stack argument, plain RET; its result is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZHitmanActionGuiAddItemInInventory_dtor_ZHitmanActionGuiAddItemInInventory.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionGuiAddItemInInventory_dtor_ZHitmanActionGuiAddItemInInventory(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
