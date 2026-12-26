// ZItemWeapon vtable slot 216 -- 0x00477180 -- if vf206 reports "yes", call the original item method 0x004746C0 (ZItem_vf171) with (0, 0) and set the byte this+0xEE to 1.
//
//   uint32_t __thiscall ZItemWeapon_vf216(ZItemWeapon* this);          // RET; EAX = the 0x004746C0 result when it was called, else 0 (the vf206 result)
//
// r = this.vf206();
// if (r != 0) { callThis(0x004746C0, this, 0, 0);  *(uint8_t*)(this + 0xEE) = 1; }   // the byte store does not touch EAX
// return r != 0 ? <0x004746C0 result> : r;                                           // EAX at the RET is the last callee's result: callers may read it
// Verified in the function lab (tests/lab/ZItemWeapon_vf216.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf216(void* self, void* /*edx*/) {
    const uint32_t r = h2::vcall<uint32_t>(self, 206);
    if (r == 0) return r;
    const uint32_t res = h2::callThis<uint32_t>(0x004746C0, self, 0u, 0u);
    wr<uint8_t>(self, 0xEE, 1);
    return res;
}

} // namespace h2::impl
