// ZItem vtable slot 188 -- 0x004745A0 -- call slot 183 on this, then slot 32 of the object at this->+0x74 with (a1, (float)a2 * 2^-10, 0).
//
//   uint32_t __thiscall ZItem_vf188(ZItem* this, uint32_t a1, int32_t a2);   // RET 8; returns whatever the second call returned (EAX / ST0 untouched)
//
// vcall(this, slot 183);  o = this->+0x74;  vcall(o, slot 32, a1, (float)((double)a2 * 0.0009765625f), 0).
// The float argument is the int a2 converted at x87 precision, multiplied by the float at 0x0063B854 and rounded to float.
// Verified in the function lab (tests/lab/ZItem_vf188.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf188(void* self, void* /*edx*/, uint32_t a1, int32_t a2) {
    h2::vcall<void>(self, 183);
    const void* o = rdp(self, 0x74);
    const float scaled = static_cast<float>(static_cast<double>(a2) * 0.0009765625f);
    return h2::vcall<uint32_t>(o, 32, a1, scaled, 0u);
}

} // namespace h2::impl
