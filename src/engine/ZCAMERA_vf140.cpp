// ZCAMERA vtable slot 140 -- 0x00435590 -- if this->0x1C is non-zero, return 0x00424330(g_pSysInterface->0x98, this->0x1C) when that is non-zero; otherwise return g_pSysInterface->0x98->0xAD8.
//
//   uint32_t __thiscall ZCAMERA_vf140(ZCAMERA* this);     // RET
//
// if (this->0x1C != 0) {
//     eax = 0x00424330(g_pSysInterface->0x98 /*ECX*/, this->0x1C);   // __thiscall, 1 stack arg
//     if (eax != 0) return eax;                                      // the callee's full EAX
// }
// return g_pSysInterface->0x98->0xAD8;                              // the global is read a second time here
//
// Callee-EAX: 0x00424330 writes the full EAX on every path (see ZAllocMany_vf191). Globals: 0x006A8C64 is read once before the call and once again after it (only on the
// fall-through path), as in the original. Verified in the function lab (tests/lab/ZCAMERA_vf140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_vf140(void* self, void* /*edx*/) {
    const uint32_t field1C = h2::rd<uint32_t>(self, 0x1C);
    if (field1C != 0) {
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t eax = h2::callThis<uint32_t>(0x00424330, engine, field1C);
        if (eax != 0) return eax;
    }
    const void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::rd<uint32_t>(engine2, 0xAD8);
}

} // namespace h2::impl
