// ZGROUP::vf055 -- 0x00440F10 -- forward to vf56 and, if this object is not "owned" (vf9 == 0), ask arg1 for something with a fixed vector.
//
//   uint32_t __thiscall ZGROUP_vf055(ZGROUP* this, void* a1, uint32_t a2, uint32_t a3, uint32_t a4);  // RET 0x10; RETURNS a leftover EAX (callers use it), see below
//
// if (this->0x8->0x68 == 0 && !(this->0x14 & 1)) return (uint32_t)this->0x8;       // EAX still holds the owner pointer loaded at the start
// this.vf56(a1, a2, a3, a4);
// r = this.vf9();  if (r != 0) return r;
// v = {5000.0f, 1.0f, 5000.0f};  return a1.vf106(a3, a4, &v);
// (`v` is a 12-byte local of the original; only its address is passed.) Verified in the function lab (tests/lab/ZGROUP_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf055(void* self, void* /*edx*/, void* a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    void* const owner = rdp(self, 0x8);
    if (rd<uint32_t>(owner, 0x68) == 0 && (rd<uint8_t>(self, 0x14) & 1u) == 0) return (uint32_t)(uintptr_t)owner;
    h2::vcall<void>(self, 56, a1, a2, a3, a4);
    const uint32_t r = h2::vcall<uint32_t>(self, 9);
    if (r != 0) return r;
    float v[3] = {5000.0f, 1.0f, 5000.0f};
    return h2::vcall<uint32_t>(a1, 106, a3, a4, &v[0]);
}

} // namespace h2::impl
