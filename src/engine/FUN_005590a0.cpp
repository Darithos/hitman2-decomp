// FUN_005590a0 -- 0x005590A0 -- selectlist: map three values through 0x00424330 (engine object [g_pSysInterface+0x98], __thiscall, 1 stack arg each) and store the results in this+0xFA / +0xFE / +0x102.
//
//   uint32_t __thiscall FUN_005590a0(void* this, uint32_t a, uint32_t b, uint32_t c);   // RET 12
//   this+0xFA = 0x00424330([[sys]+0x98], a) ; this+0xFE = 0x00424330([[sys]+0x98], b) ; this+0x102 = r3 = 0x00424330([[sys]+0x98], c) ; return r3 ;
//   EAX AT THE RET: the third call's result in full (0x00424330 = `mov ecx,[ecx+4] ; jmp 0x00428470`, writes all of EAX on both its paths per the sibling CCutSequenceList_LoadInit2).
// The global g_pSysInterface (0x006A8C64) is re-read before every call, as the original; b and c are stack arguments read after the first call. Verified in tests/lab/FUN_005590a0.cpp. Not hooked.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005590a0(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    const void* const e1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424330, e1, a);
    h2::wr<uint32_t>(self, 0xFA, r1);
    const void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424330, e2, b);
    h2::wr<uint32_t>(self, 0xFE, r2);
    const void* const e3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r3 = h2::callThis<uint32_t>(0x00424330, e3, c);
    h2::wr<uint32_t>(self, 0x102, r3);
    return r3;
}

} // namespace h2::impl
