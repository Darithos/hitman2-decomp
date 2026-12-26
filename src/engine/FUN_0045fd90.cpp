// FUN_0045fd90 -- 0x0045FD90 -- scalar deleting destructor (slot 0 of the class with the small vtable at 0x00646ED0; its only reference is that data word): run the destructor body through the
// 5-byte thunk 0x004216C0 (`jmp 0x005B3490`) and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_0045fd90(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004216C0(this);                                 // __thiscall, no stack argument, plain RET (the jmp target 0x005B3490 ends in a plain `ret`); its result is dead
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (ECX = this, `test byte [esp+8],1`, RET 4) and the identical shape of every scalar deleting destructor.
// Verified in the function lab (tests/lab/FUN_0045fd90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0045fd90(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004216C0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
