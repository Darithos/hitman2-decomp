// FUN_005007d0 -- 0x005007D0 -- Init-style method (data reference 0x006563D8; same shape as CMetalDetector_Init but with two members): read two values from the DBREAD stream (second stack argument)
// and store them at this+0x72 and this+0x76. The first stack argument (a ZGEOM*) is not used.
//
//   uint32_t __thiscall FUN_005007d0(void* this, void* geom /*unused*/, void* dbread);   // RET 8; EAX = the SECOND value read (`mov [esi+0x76],eax ; pop esi ; ret 8`)
//
//   v1 = 0x005C1430(dbread /*ECX*/);   *(uint32_t*)(this + 0x72) = v1;   // __thiscall, no stack argument (RET 0): DBREAD::operator unsigned int()
//   v2 = 0x005C1430(dbread /*ECX*/);   *(uint32_t*)(this + 0x76) = v2;   // the stream pointer in EDI is kept across both calls
//   return v2;
//
// Callee-EAX: 0x005C1430 ends every path in `mov eax,edx` (read: all 5 RETs), so EAX is written in full; no preload needed.
// No direct caller (vtable slot only): the convention comes from the asm (`mov edi,[esp+0x10]` after two pushes = the second stack argument, `mov esi,ecx`, `ret 8`).
// Verified in the function lab (tests/lab/FUN_005007d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005007d0(void* self, void* /*edx*/, void* /*geom*/, void* dbread) {
    const uint32_t v1 = h2::callThis<uint32_t>(0x005C1430, dbread);
    h2::wr<uint32_t>(self, 0x72, v1);
    const uint32_t v2 = h2::callThis<uint32_t>(0x005C1430, dbread);
    h2::wr<uint32_t>(self, 0x76, v2);
    return v2;
}

} // namespace h2::impl
