// FUN_00412af0 -- 0x00412AF0 (vtable slot 0 of the class at 0x0063BD00) -- scalar deleting destructor: `~T(); if (flags & 1) delete this; return this`.
//
//   void* __thiscall FUN_00412af0(void* this, uint32_t flags);      // RET 4; EAX = this
//
//   push esi ; mov esi,ecx ; call 0x00412B10                      ; thiscall, no stack argument (ECX = this); 0x00412B10 = the destructor body (SEH frame, frees [this+0xC6], then 0x00410CD0), RET plain
//   test byte [esp+8],1 ; jz skip ; push esi ; call 0x004029D0 ; add esp,4     ; 0x004029D0 = the game's free: __cdecl, one argument (caller cleans up), its result is dropped
//   skip: mov eax,esi ; pop esi ; ret 4                     ; EAX = this on every path
//
// Verified in the function lab (tests/lab/FUN_00412af0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00412af0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x00412B10, self);
    if ((flags & 1u) != 0) h2::callCdecl<void>(0x004029D0, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
