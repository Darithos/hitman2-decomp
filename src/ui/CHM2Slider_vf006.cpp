// CHM2Slider vtable slot 6 -- 0x00534580 -- deserialize the slider from a stream: base-class read, and if it reports success read the member block at +0xE9.
//
//   uint32_t __thiscall CHM2Slider_vf006(CHM2Slider* this, ZStream* stream);     // RET 4; EAX depends on the path, see below
//
// r = callThis(0x004C3930, this, stream);                                        // base read (__thiscall, 1 stack arg, RET 4); only AL is tested
// if (AL(r) == 0) return r;                                                      // EAX = the full base result (AL == 0, upper bits as the callee left them)
// return callThis(0x00533D60, this + 0xE9, stream);                              // member-block read (__thiscall, 1 stack arg, RET 4); EAX = its result (it sets only AL = 1)
//
// Both results are passed through in full (the upper 24 bits are whatever the callee leaves). Neither callee can leak the caller's EAX: 0x004C3930 reaches 0x0043BC30
// (chain 0x004BF1F0 -> 0x0043F130 -> 0x0043BC30), which loads EAX (`lea eax,[esi+0x14]`) in its first instruction after the register saves; 0x00533D60 starts with
// `lea eax,[esi+4]`.
// Verified in the function lab (tests/lab/CHM2Slider_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Slider_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004C3930, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    return h2::callThis<uint32_t>(0x00533D60, static_cast<uint8_t*>(self) + 0xE9, stream);
}

} // namespace h2::impl
