// CIngameMap_Load2 -- 0x0053FDB0 -- CIngameMap virtual method (ingamemap.cpp): clear two dwords of the map object and return 0.
//
//   uint32_t __thiscall CIngameMap_Load2(void* this);        // plain RET, no stack argument; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   this+0x266 = 0;  this+0x26A = 0;                         // two dwords, both stored from the zeroed EAX
//   return 0;
//
// Referenced only from a vtable slot (0x0065B0CC): slot 7 of the vtable 0x0065B0B0 that the CIngameMap constructor 0x0053EF40 stores into [this] (`mov [esi],0x0065B0B0` at 0x0053EFC6).
// The convention (this in ECX, nothing on the stack) comes from the asm. The PS2 twin (CIngameMap::Load2, 12 bytes) clears this+0x268 and this+0x26C: the PC asm wins (field
// offsets differ between the builds).
// Verified in the function lab (tests/lab/CIngameMap_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CIngameMap_Load2(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x266, 0u);
    h2::wr<uint32_t>(self, 0x26A, 0u);
    return 0u;
}

} // namespace h2::impl
