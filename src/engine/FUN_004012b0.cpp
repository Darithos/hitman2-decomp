// FUN_004012b0 -- 0x004012B0 -- scalar deleting destructor (vtable slot 0 of a class): run the destructor body 0x004012D0 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_004012b0(void* this, uint32_t flags);              // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004012D0(this);                                                   // __thiscall, no stack argument, ECX = this (a 5-byte tail jump `jmp 0x005ADD80` that reads ECX); its result is not used
//   if (flags & 1) 0x004029D0(this);                              // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Only data references (vtable slot 0x0063B280): no direct caller, so the convention comes from the asm (ECX read first, RET 4).
// Verified in the function lab (tests/lab/FUN_004012b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004012b0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004012D0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
