// FUN_004170b0 -- 0x004170B0 -- sysinterfaceps2.cpp (module guess): in the 5-byte record i of the table at this+0xD08, when bit 3 of its first byte is set, clear bit 4 of that byte.
//
//   uint32_t __thiscall FUN_004170b0(void* this, uint32_t i);    // RET 4
//
//   p = this + i*5 + 0xD08;                 // lea ecx,[ecx+eax*4] ; lea ecx,[eax+ecx+0xd08]   (32-bit wrap-around arithmetic)
//   b = *p; if (b & 8) *p = b & 0xEF;      // one byte read, one byte write
//   EAX = i with AL cleared                 // eax = i ; mov al,[ecx] ; ... ; xor al,al  -> (i & 0xFFFFFF00), all of EAX defined
//
// Convention: reads ECX before writing it, RET 4: __thiscall with one stack argument. Referenced only as a table slot (table 0x0063BEC0, dword 0x0063C00C = slot 83); no direct caller.
// Verified in the function lab (tests/lab/FUN_004170b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004170b0(void* self, void* /*edx*/, uint32_t i) {
    uint8_t* const p = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(self) + i * 5u + 0xD08u);
    const uint8_t b = h2::rd<uint8_t>(p, 0);
    if (b & 0x08u) h2::wr<uint8_t>(p, 0, static_cast<uint8_t>(b & 0xEFu));
    return i & 0xFFFFFF00u;
}

} // namespace h2::impl
