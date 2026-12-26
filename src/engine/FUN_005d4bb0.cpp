// FUN_005d4bb0 -- 0x005D4BB0 -- scalar deleting destructor (vtable slot at 0x0066108C, SDL/script-engine class): run the destructor body 0x004216C0 and, when bit 0 of the flag argument is set,
// free the object. Returns this. (Same bytes as FUN_005d4b70, a different class.)
//
//   void* __thiscall FUN_005d4bb0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004216C0(this);                       // __thiscall, no stack argument, plain RET: a 5-byte `jmp 0x005B3490` thunk (the destructor body, reads ECX); its result is dead
//   if (flags & 1) 0x005F4400(this);        // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// No direct caller (data reference 0x0066108C only: a vtable slot): the convention comes from the asm (ECX = this saved into ESI, one stack argument tested with `test byte ptr [esp+8],1`,
// `RET 4`). The flag test reads only the low byte of the argument, which is the same bit.
// Verified in the function lab (tests/lab/FUN_005d4bb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005d4bb0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004216C0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
