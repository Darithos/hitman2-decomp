// ZCONTROL::vf176 -- 0x004BF5D0 -- unless this->0x70 == 0x20: set bit 1 of this->0x6C, vf180(0x20), and tell the object vf170 returns (vf182(this, 1)).
//
//   uint32_t __thiscall ZCONTROL_vf176(ZCONTROL* this);                                               // RET; callers read EAX (see below)
//
// if (this->0x70 == 0x20) return <caller's EAX on entry>;
// this->0x6C |= 2;  this.vf180(0x20);  o = this.vf170();  if (!o) return o (= 0);  return o.vf182(this, 1);
// EAX at return (eax_task.md audit):
//   this->0x70 == 0x20 : EAX is never written, so it is the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX for the
//                        functions whose second parameter is named `entryEax`);
//   o == 0             : EAX = o = 0 (the `test eax,eax` leaves the vf170 result in EAX);
//   o != 0             : the result of the vf182 call (the original passes it straight through).
// The result of the vf180 call is overwritten by the vf170 call and is not observable.
// Verified in the function lab (tests/lab/ZCONTROL_vf176.cpp), EAX compared on every path. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf176(void* self, uint32_t entryEax) {
    if (rd<uint32_t>(self, 0x70) == 0x20u) return entryEax;
    wr<uint32_t>(self, 0x6C, rd<uint32_t>(self, 0x6C) | 2u);
    h2::vcall<void>(self, 180, 0x20u);
    void* const o = h2::vcall<void*>(self, 170);
    if (o == nullptr) return 0u;
    return h2::vcall<uint32_t>(o, 182, static_cast<const void*>(self), 1u);
}

} // namespace h2::impl
