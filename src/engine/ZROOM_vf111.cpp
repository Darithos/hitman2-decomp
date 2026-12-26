// ZROOM vtable slot 111 -- 0x0044EE20 -- copy the two room links from another room when it is of class 0x100021, then run the base-class (ZTreeGroup) vf111.
//
//   uint32_t __thiscall ZROOM_vf111(ZROOM* this, ZROOM* other);   // RET 4; EAX = the result of ZTreeGroup_vf111 (the last call), passed straight through
//
// if (other.vf115(0x100021) & 0xFF) {            // vtable slot 0x1CC/4 = 115 of `other`; only AL is tested
//     this->0x8B = other->0x8B;  this->0x87 = other->0x87;       // in this order
// }
// return callThis(0x004556D0, this, other);      // ZTreeGroup_vf111, __thiscall, RET 4
// Verified in the function lab (tests/lab/ZROOM_vf111.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_vf111(void* self, void* /*edx*/, void* other) {
    if (h2::vcall<uint8_t>(other, 115, 0x00100021u) != 0) {
        wr<uint32_t>(self, 0x8B, rd<uint32_t>(other, 0x8B));
        wr<uint32_t>(self, 0x87, rd<uint32_t>(other, 0x87));
    }
    return h2::callThis<uint32_t>(0x004556D0, self, other);
}

} // namespace h2::impl
