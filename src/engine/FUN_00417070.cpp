// FUN_00417070 -- 0x00417070 -- sysinterfaceps2.cpp (module guess): in the 5-byte record i of the table at this+0xD08, when bit 1 of its first byte is set, clear bit 7 of that byte.
//
//   uint32_t __thiscall FUN_00417070(void* this, uint32_t i);    // RET 4
//
//   p = this + i*5 + 0xD08;                 // lea ecx,[ecx+eax*4] ; lea ecx,[eax+ecx+0xd08]   (32-bit wrap-around arithmetic)
//   b = *p; if (b & 2) *p = b & 0x7F;      // one byte read, one byte write
//   EAX = i with AL cleared                 // eax = i (mov eax,[esp+4]); mov al,[ecx] ; ... ; xor al,al  -> (i & 0xFFFFFF00), all of EAX defined
//
// Convention: reads ECX before writing it, RET 4: __thiscall with one stack argument. Referenced only as a table slot (table 0x0063BEC0, dword 0x0063C004 = slot 81); no direct caller.
// Siblings of the same shape: FUN_00417090 (bit 2 -> clear bit 5), FUN_004170b0 (bit 3 -> clear bit 4), each written by hand.
// Verified in the function lab (tests/lab/FUN_00417070.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00417070(void* self, void* /*edx*/, uint32_t i) {
    uint8_t* const p = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(self) + i * 5u + 0xD08u);
    const uint8_t b = h2::rd<uint8_t>(p, 0);
    if (b & 0x02u) h2::wr<uint8_t>(p, 0, static_cast<uint8_t>(b & 0x7Fu));
    return i & 0xFFFFFF00u;
}

} // namespace h2::impl
