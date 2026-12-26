// ZActionDropItem_dtor_ZActionDropItem -- 0x00485310 -- ~ZActionDropItem as a scalar deleting destructor: run the destructor body 0x00526B80 (it only stores the base-class vtable
// 0x0064B380 into this[0]) and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZActionDropItem_dtor_ZActionDropItem(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00526B80(this);                                 // __thiscall, no stack argument, plain RET (reads ECX only; its EAX is not used)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZActionDropItem_dtor_ZActionDropItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZActionDropItem_dtor_ZActionDropItem(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
