// ZHitmanActionStrangulate_dtor_ZHitmanActionStrangulate -- 0x00524410 -- scalar deleting destructor of ZHitmanActionStrangulate (referenced only from its vtable slot): run the destructor body 0x00526B80 (which only stores the base class vtable 0x0064B380 into this[0])
// and, when bit 0 of the flag argument is set, free the object with 0x004029D0 (operator delete). Returns this.
//
//   void* __thiscall ZHitmanActionStrangulate_dtor_ZHitmanActionStrangulate(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x00526B80(this);                  // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead
//   if (flags & 1) 0x004029D0(this);   // __cdecl (plain RET, `add esp,4` after the call, reads no ECX), one stack argument; its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZHitmanActionStrangulate_dtor_ZHitmanActionStrangulate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionStrangulate_dtor_ZHitmanActionStrangulate(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00526B80, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
