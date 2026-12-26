// CHM2Slider vtable slot 82 -- 0x00534530 -- run the base-class handler 0x004C3120, then set this->0xAB at +0x74.
//
//   uint32_t __thiscall CHM2Slider_vf082(CHM2Slider* this);                      // plain RET; EAX = the result of 0x004C3120
//
// r = callThis(0x004C3120, this);                                                // __thiscall, no stack args, plain RET
// *(uint32_t*)(this + 0x74) = 0xAB;                                              // stored AFTER the call (the callee may write that field too)
// return r;                                                                      // the original's EAX is still the callee's result at the RET
//
// 0x004C3120 ends with two virtual calls whose EAX flows out, and it writes EAX unconditionally on every path (`mov eax,[edi+0xAC]` at 0x004C3304), so its result does not
// depend on the caller's EAX at the call: no EAX preloading is needed.
// Verified in the function lab (tests/lab/CHM2Slider_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Slider_vf082(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x004C3120, self);
    wr<uint32_t>(self, 0x74, 0xABu);
    return r;
}

} // namespace h2::impl
