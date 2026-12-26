// FUN_004295b0 -- 0x004295B0 -- geombuffer.cpp (module guess): 1-based index -> address of a 32-byte record in the array at [this+0x51]; index 0 gives null.
//
//   uint32_t __thiscall FUN_004295b0(void* this, uint16_t index);    // RET 4 (one dword slot, only its low word is read: `mov ax,word ptr [esp+4]`)
//
//   if (index == 0) return 0;                       // xor eax,eax
//   return [this+0x51] + index * 32 - 0x20;         // movzx eax,ax ; shl eax,5 ; lea eax,[eax+ecx-0x20]   (all of EAX on both paths)
//
// Convention: reads ECX ([ecx+0x51]) before writing it, ends in RET 4: __thiscall with one stack argument. Referenced only as a table slot (table 0x0063F598, dword 0x0063F5F4 =
// slot 23 of that table); no direct caller (census r1225; no Ghidra function).
// Verified in the function lab (tests/lab/FUN_004295b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004295b0(void* self, void* /*edx*/, uint32_t index) {
    const uint16_t ax = static_cast<uint16_t>(index);
    if (ax == 0) return 0u;
    return static_cast<uint32_t>(ax) * 32u + h2::rd<uint32_t>(self, 0x51) - 0x20u;
}

} // namespace h2::impl
