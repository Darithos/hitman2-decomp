// FUN_004fd1a0 -- 0x004FD1A0 -- vtable method (the only reference is a data one, a vtable slot at 0x00655C24): when the low word of the first argument equals the
// word at this+0x263 run 0x004FD290(this), then forward both arguments to 0x005063E0.
//
//   uint32_t __thiscall FUN_004fd1a0(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the result of 0x005063E0
//
//   if ((uint16_t)a == *(uint16_t*)(this + 0x263)) 0x004FD290(this);      // `cmp di,word ptr [esi+0x263] ; jnz` : an UNALIGNED word read; __thiscall, no stack argument (RET 0), result dead
//   return 0x005063E0(this, a, b);                                         // __thiscall, 2 stack arguments (RET 8; `push b ; push a ; mov ecx,esi ; call`)
//
// Callee-EAX: 0x005063E0 ends every path in `xor eax,eax ; pop ebx ; ret 8` (read: all 15 RETs), so EAX is written in full (0) there and no preload is needed.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `[esp+0xc]` / `[esp+0x10]` = the two stack arguments, `ret 8`).
// Verified in the function lab (tests/lab/FUN_004fd1a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004fd1a0(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    if (static_cast<uint16_t>(a) == h2::rd<uint16_t>(self, 0x263)) h2::callThis<uint32_t>(0x004FD290, self);
    return h2::callThis<uint32_t>(0x005063E0, self, a, b);
}

} // namespace h2::impl
