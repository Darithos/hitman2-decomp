// CHM2Button vtable slot 111 -- 0x00534330 -- copy from another object: the ZBUTTON part (0x004BEAF0), then, if `src` is a CHM2Button-kind (type 0x0010042B), the +0xB4 part.
//
//   uint32_t __thiscall CHM2Button_vf111(CHM2Button* this, CHM2Button* src);     // RET 4
//
// 1. callThis(0x004BEAF0, this, src)                       (ZBUTTON_vf111, RET 4; result ignored)
// 2. r = src->vf115(0x0010042B)                            (vtable re-read from src AFTER step 1; slot 0x1CC/4 = 115, RET 4 = IsKindOf)
// 3. if (AL(r) == 0) return r;                             (only AL is tested; the original leaves the full EAX of the virtual call)
// 4. return callThis(0x00533D10, this + 0xB4, src + 0xB4)  (RET 4; its result [src+0xBC] is what the original leaves in EAX)
// The slot-115 target is 0x0043E880 in all 114 known vtables; it writes EAX before it can leave the caller's, so the vcall result never depends on the EAX
// at the call. Verified in the function lab (tests/lab/CHM2Button_vf111.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Button_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x004BEAF0, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x0010042Bu);
    if ((r & 0xFFu) == 0) return r;
    return h2::callThis<uint32_t>(0x00533D10, static_cast<uint8_t*>(self) + 0xB4, static_cast<uint8_t*>(src) + 0xB4);
}

} // namespace h2::impl
