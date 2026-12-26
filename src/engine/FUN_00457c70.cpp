// FUN_00457c70 -- 0x00457C70 -- store a pointer through the argument: *out = (this[+0x14] != 0) ? this[+0x14] : g_pSysInterface[+0x38]; returns out.
// Callers (GetActiveAnim, CalcNewSpeed, GotControl, FUN_0052b3e0, FUN_0052b580 ...): `push out ; mov ecx,this ; call` (EAX is read: the result is dereferenced / compared).
//
//   uint32_t* __thiscall FUN_00457c70(void* this, uint32_t* out);   // RET 4; EAX = out (`mov eax,[esp+4]` then the store; all of EAX)
//
//   v = [this+0x14];  if (v == 0) v = [ [0x006A8C64] + 0x38 ];  [out] = v;  return out;
//
// The global g_pSysInterface (0x006A8C64) is read only when [this+0x14] is 0 and is dereferenced unchecked (a null global would crash the original too).
// `out` is written after both reads (an `out` that aliases this+0x14 behaves as in the original).
// Verified in the function lab (tests/lab/FUN_00457c70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00457c70(void* self, void* /*edx*/, void* out) {
    uint32_t v = h2::rd<uint32_t>(self, 0x14);
    if (v == 0u) {
        void* const sys = h2::gp(0x006A8C64);
        v = h2::rd<uint32_t>(sys, 0x38);
    }
    h2::wr<uint32_t>(out, 0, v);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
