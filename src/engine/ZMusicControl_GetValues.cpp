// ZMusicControl_GetValues -- 0x004A9EC0 -- (soundcontrol.cpp; called by Init at 004A9EB5 and Load at 004AA0A9) read the music control's fields from a script value stream (a parser object whose
// current record is consumed by each getter).
//
//   uint32_t __thiscall ZMusicControl_GetValues(void* this, void* parser);   // RET 4; EAX = (result of the last 0x005C1330 call & 0xFFFFFF00) | 1 (the original ends `mov al,1`)
//
//   G1(p) = 0x005C1430(p)  __thiscall, no stack arg, plain RET, writes all of EAX (`mov eax,edx`): the next integer
//   G2(p) = 0x005C1530(p)  same shape but ends `mov ax,dx`: only AX is defined, only AX is used (stored as a word)
//   G3(p) = 0x005C1330(p)  same shape as G1 (the next value, tested for non-zero)
//   S(p, d) = 0x005C10C0(p, d)  __thiscall, ONE stack arg = the destination object pointer, RET 4
//   [this+0x72] = G1(parser);  S(parser, this+0x76);  [this+0x122] = G1(parser);  S(parser, this+0x126);
//   (word)[this+0x1D2] = G2(parser);  (word)[this+0x1D4] = G2(parser);  (byte)[this+0x1D6] = (G3(parser) != 0);
//   return (r & 0xFFFFFF00) | 1;     // r = the G3 result
//
// The store of [this+0x122] happens BEFORE the second S call (after the G1 call), as in the original. Verified in the function lab (tests/lab/ZMusicControl_GetValues.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMusicControl_GetValues(void* self, void* /*edx*/, void* parser) {
    auto at = [&](uint32_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self) + off); };
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1430, parser));
    h2::callThis<uint32_t>(0x005C10C0, parser, at(0x76));
    const uint32_t v2 = h2::callThis<uint32_t>(0x005C1430, parser);
    h2::wr<uint32_t>(self, 0x122, v2);
    h2::callThis<uint32_t>(0x005C10C0, parser, at(0x126));
    h2::wr<uint16_t>(self, 0x1D2, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, parser)));
    h2::wr<uint16_t>(self, 0x1D4, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, parser)));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1330, parser);
    h2::wr<uint8_t>(self, 0x1D6, r != 0u ? 1 : 0);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
