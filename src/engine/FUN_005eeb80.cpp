// FUN_005eeb80 -- 0x005EEB80 -- predicate: is the dword at (this->[0x4A04] + a) equal to 1? Vtable slot (data refs 0x00661490, 0x00661880).
//
//   uint32_t __thiscall FUN_005eeb80(void* this, uint32_t a);   // RET 4; only AL is written (`mov al,1` / `xor al,al`): EAX = (X & 0xFFFFFF00) | AL, X as below
//
//   if (a == 0)            return (entryEax & 0xFFFFFF00) | 0;    // EDX = a only; EAX untouched: the caller's EAX
//   p = [this+0x4A04];
//   if (p == 0)            return 0;                              // EAX = p = 0
//   if ([p + a] == 1)      return (p & 0xFFFFFF00) | 1;           // EAX = p
//   return p & 0xFFFFFF00;                                        // EAX = p, AL cleared
//
// R1: the second parameter is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX): the a == 0 path never writes EAX.
// Verified in the function lab (tests/lab/FUN_005eeb80.cpp; EaxThunk), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eeb80(void* self, uint32_t entryEax, uint32_t a) {
    if (a == 0u) return entryEax & 0xFFFFFF00u;
    const uint32_t p = h2::rd<uint32_t>(self, 0x4A04);
    if (p == 0u) return 0u;
    if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), a) == 1u) return (p & 0xFFFFFF00u) | 1u;
    return p & 0xFFFFFF00u;
}

} // namespace h2::impl
