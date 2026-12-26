// ZSlider vtable slot 6 -- 0x004C3930 -- load the slider from a save stream: ZCONTROL base read, then (if it succeeded) the slider's own fields.
//
//   uint32_t __thiscall ZSlider_vf006(ZSlider* this, ZLoadGame* stream);            // RET 4; EAX depends on the path, see below
//
// r = callThis(0x004BF1F0, this, stream);                  // ZCONTROL_vf006 (__thiscall, 1 stack arg, RET 4); only AL is tested
// if (AL(r) == 0) return r;                                // EAX = the full base result (AL == 0)
// stream >> (int*)(this + 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4)   // 0x0042BDE0(stream, ptr) (__thiscall, RET 4)
// stream >> (REFTAB*)(this + 0xC8)                         // 0x0042C010(stream, this + 0xC8)
// stream >> (int*)(this + 0xE4)                            // 0x0042BDE0
// return (lastResult & 0xFFFFFF00) | 1;                    // `mov al,1` after the last call: bits 8..31 are the result of that call
//
// EAX AT THE RET: success path = (result of the last 0x0042BDE0 call & 0xFFFFFF00) | 1. 0x0042BDE0 always returns `mov eax,esi` (the stream); the lab mock returns a random full EAX and the
// version must pass its upper 24 bits through. Failure path = the base result untouched. No callee returns the caller's EAX: the chain 0x004BF1F0 -> 0x0043F130 -> 0x0043BC30 always ends in
// `mov al,1` on an EAX that depends only on the object / the stream (so the AL == 0 path cannot happen in practice, but is reproduced), 0x0042BDE0 / 0x0042C010 end in `mov eax,esi`.
// Verified in the function lab (tests/lab/ZSlider_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004BF1F0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    uint8_t* const base = static_cast<uint8_t*>(self);
    static const uint16_t kOffs[] = {0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4};
    for (unsigned i = 0; i < sizeof kOffs / sizeof kOffs[0]; ++i)
        h2::callThis<uint32_t>(0x0042BDE0, stream, base + kOffs[i]);
    h2::callThis<uint32_t>(0x0042C010, stream, base + 0xC8);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0xE4);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
