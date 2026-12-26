// ZItemWeapon vtable slot 215 -- 0x00477160 -- if vf206 reports "yes", call the original item method 0x004746C0 (ZItem_vf171) with (6, 0).
//
//   uint32_t __thiscall ZItemWeapon_vf215(ZItemWeapon* this);                       // RET; EAX = the 0x004746C0 result when it was called, else 0 (the vf206 result)
//
// r = this.vf206();  if (r != 0) return callThis(0x004746C0, this, 6, 0);  return r;      // EAX at the RET is the last callee's result: callers may read it
// First function of the lab v2 pipeline (direct call mocked: tests/lab/callmock.h). Verified in the function lab (tests/lab/ZItemWeapon_vf215.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf215(void* self, void* /*edx*/) {
    const uint32_t r = h2::vcall<uint32_t>(self, 206);
    if (r != 0) return h2::callThis<uint32_t>(0x004746C0, self, 6u, 0u);
    return r;
}

} // namespace h2::impl
