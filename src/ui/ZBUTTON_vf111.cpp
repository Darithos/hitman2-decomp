// ZBUTTON vtable slot 111 -- 0x004BEAF0 -- copy/assign from another button: runs the base copy 0x004BF080 (ZCONTROL_vf111) with `other`, then copies four dwords from `other`.
//
//   uint32_t __thiscall ZBUTTON_vf111(ZBUTTON* this, const ZBUTTON* other);          // RET 4; EAX = the last dword it loaded: other->0xAC (read AFTER the call and the earlier stores)
//
// callThis(0x004BF080, this, other);                                                  // base copy (RET 4); its result is ignored
// this->0xA4 = other->0xA4;  this->0xA8 = other->0xA8;  this->0xB0 = other->0xB0;  this->0xAC = other->0xAC;     // in exactly this order, each source re-read from memory
// return other->0xAC;                                                                  // the original's EAX at the RET is the value it just loaded for the last store
//
// `other` is kept in EDI across the call (the pointer itself is not re-read), but every field of it is read from memory after the call and in this order, so an
// overlapping `this`/`other` behaves as in the original. Verified in the function lab (tests/lab/ZBUTTON_vf111.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBUTTON_vf111(void* self, void* /*edx*/, const void* other) {
    h2::callThis<uint32_t>(0x004BF080, self, other);
    wr<uint32_t>(self, 0xA4, rd<uint32_t>(other, 0xA4));
    wr<uint32_t>(self, 0xA8, rd<uint32_t>(other, 0xA8));
    wr<uint32_t>(self, 0xB0, rd<uint32_t>(other, 0xB0));
    const uint32_t last = rd<uint32_t>(other, 0xAC);
    wr<uint32_t>(self, 0xAC, last);
    return last;
}

} // namespace h2::impl
