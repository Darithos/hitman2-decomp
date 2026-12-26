// FUN_0042a0c0 -- 0x0042A0C0 -- resolve a packed geom reference in place: *out = GeomRefToBasePtr(engine, (v & ~7) + 0x60 | 0x40000000) | (v & 7) (callers FUN_0042A010 0x0042A04C,
// FUN_0042A070 0x0042A088/0x0042A098/0x0042A0A8: `push <a3> ; push <v> ; push <out> ; mov ecx,edi ; call`; ECX is loaded by the callers but NOT read here).
//
//   uint32_t __stdcall FUN_0042a0c0(uint32_t* out, uint32_t v, uint32_t unused);    // RET 0xC: three stack arguments, the third is never read; EAX: see below
//
//   if ((v & ~7) == 0) return 0;                                // the `and eax,-8 ; jz` leaves EAX = 0 (nothing is stored)
//   ref = ((v & ~7) + 0x60) | 0x40000000;
//   engine = [[0x006A8C64] + 0x98];                              // g_pSysInterface (global POINTER, used unchecked) -> the ZEngineDataBase
//   r = 0x00424320(engine, ref);                                 // __thiscall, ONE stack argument (`mov ecx,[ecx+4] ; jmp 0x00428400`, which ends in `ret 4`); every ret of the chain writes EAX
//   *out = r | (v & 7);                                          // `or eax,esi ; mov [ecx],eax`, out = the first argument, re-read from the stack after the call
//   return r | (v & 7);                                          // EAX = the stored value, all of EAX
//
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/FUN_0042a0c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042a0c0(void* /*ecx*/, void* /*edx*/, void* out, uint32_t v, uint32_t /*unused*/) {
    const uint32_t hi = v & 0xFFFFFFF8u;
    if (hi == 0u) return 0u;
    const uint32_t ref = (hi + 0x60u) | 0x40000000u;
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424320, engine, ref);
    const uint32_t res = r | (v & 7u);
    h2::wr<uint32_t>(out, 0, res);
    return res;
}

} // namespace h2::impl
