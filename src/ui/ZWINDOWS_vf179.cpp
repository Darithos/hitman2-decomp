// ZWINDOWS::vf179 -- 0x004BD360 -- flush a pending value: tell the object at this->0x68 (vf142 if the value equals the constant at 0x0063B7F0, else vf141) and reset it to -1.0.
//
//   uint32_t __thiscall ZWINDOWS_vf179(ZWINDOWS* this);                                               // RET; callers read EAX (see below)
//
// if (this->0x1D0 == 0xBF800000 /* -1.0f bits */) return <caller's EAX on entry>;
// if ((float)this->0x1D0 == K) r = this->0x68.vf142();  else r = this->0x68.vf141();                  // K = the float at 0x0063B7F0; NaN takes the vf141 branch
// this->0x1D0 = 0xBF800000;  return r;
// EAX at return (eax_task.md audit):
//   flush path (vf142 / vf141 call) : EAX = the result of that call (the original passes it straight through; the `mov [this+0x1D0],-1.0` after it does not touch EAX).
//                                     The x87 status word of the FCOMP (FNSTSW AX) is overwritten by the vtable load before the call, so it is not observable;
//   skip path (this->0x1D0 == -1.0) : EAX is never written, so it is the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX
//                                     for the functions whose second parameter is named `entryEax`).
// Verified in the function lab (tests/lab/ZWINDOWS_vf179.cpp), EAX compared on every path. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOWS_vf179(void* self, uint32_t entryEax) {
    if (rd<uint32_t>(self, 0x1D0) == 0xBF800000u) return entryEax;
    const float v = rd<float>(self, 0x1D0);
    void* const obj = rdp(self, 0x68);
    const float k = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7F0u)), 0);
    uint32_t result;
    if (v == k) result = h2::vcall<uint32_t>(obj, 142);
    else result = h2::vcall<uint32_t>(obj, 141);
    wr<uint32_t>(self, 0x1D0, 0xBF800000u);
    return result;
}

} // namespace h2::impl
