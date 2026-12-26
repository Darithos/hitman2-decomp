// CMetalDetector_Init -- 0x004FF500 -- CMetalDetector::Init(ZGEOM*, DBREAD&) (c4_1metaldetector.cpp; vtable slot, data references 0x0064E518 / 0x006539B8 / 0x00655F70): read one value from the DBREAD
// stream and store it in the member at this+0x72. The ZGEOM argument is not used.
//
//   uint32_t __thiscall CMetalDetector_Init(void* this, void* geom /*unused*/, void* dbread);   // RET 8; EAX = the value read (`mov [esi+0x72],eax ; pop esi ; ret 8`, EAX untouched after the call)
//
//   v = 0x005C1430(dbread /*ECX*/);                    // __thiscall, no stack argument (RET 0): DBREAD::operator unsigned int(), reads one tagged value (float -> int via 0x005A145C etc.) and advances
//   *(uint32_t*)(this + 0x72) = v;                     // unaligned dword store
//   return v;
//
// PS2 twin (decomp/lab/004FF500.ps2.c): `*(uint32*)(this+0x74) = DBREAD::operator uint(param_2)`: same shape, the PS2 member offset differs (0x74 vs PC 0x72: alignment), the asm wins.
// Callee-EAX: 0x005C1430 ends every path in `mov eax,edx` (read: all 5 RETs), so EAX is written in full; the original's EAX is the callee's, no preload needed.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `mov ecx,[esp+0xc]` = the second stack argument, `ret 8`; the first stack argument is never read).
// Verified in the function lab (tests/lab/CMetalDetector_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMetalDetector_Init(void* self, void* /*edx*/, void* /*geom*/, void* dbread) {
    const uint32_t v = h2::callThis<uint32_t>(0x005C1430, dbread);
    h2::wr<uint32_t>(self, 0x72, v);
    return v;
}

} // namespace h2::impl
