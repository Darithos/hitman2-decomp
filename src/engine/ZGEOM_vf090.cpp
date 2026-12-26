// ZGEOM vtable slot 90 -- 0x0043C780 -- call slot 24 (0x60) of the object g_pSysInterface->0x18A0->0x1C with a 0x48-byte local, a2, a1, a1+0xC, the byte a1->0x6C and -1.
//
//   uint32_t __thiscall ZGEOM_vf090(ZGEOM* this, uint32_t a1, uint32_t a2);     // RET 8; `this` (ECX) is overwritten before use and is not read
//
// uint8_t frame[0x48];                                    // `sub esp,0x48`: the callee may write the whole frame (R2)
// sys = g_pSysInterface;                                  // global POINTER, used unchecked
// y   = sys->0x18A0->0x1C;
// b   = (uint32_t)(byte)a1->0x6C;                          // `xor ebx,ebx; mov bl,[eax+0x6c]`
// return y->vf24(frame, a2, a1, a1 + 0xC, b, -1);          // `call [edx+0x60]`, __thiscall, 6 stack arguments (RET 0x18 in the callee)
//
// The result is the callee's EAX (the code after the call only pops and returns). Callee-EAX: the slot-24 targets of every class (data/vtables_raw.json) are
// not leaky (scripts audit_callee_eax.leaky), so a plain vcall is exact. Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZGEOM_vf090.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGEOM_vf090(void* /*ecx*/, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint8_t frame[0x48];
    const void* const sys = h2::gp(0x006A8C64);
    const void* const x = h2::rdp(sys, 0x18A0);
    const void* const y = h2::rdp(x, 0x1C);
    const void* const geom = reinterpret_cast<const void*>(static_cast<uintptr_t>(a1));
    const uint32_t b = h2::rd<uint8_t>(geom, 0x6C);
    const uint32_t p = a1 + 0xCu;
    return h2::vcall<uint32_t>(y, 0x60 / 4, static_cast<void*>(frame), a2, a1, p, b, 0xFFFFFFFFu);
}

} // namespace h2::impl
