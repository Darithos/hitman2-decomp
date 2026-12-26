// ZExplosive vtable slot 111 -- 0x00504500 -- copy the explosive's settings from another explosive, then continue with the base class copy (a tail call).
//
//   uint32_t __thiscall ZExplosive_vf111(ZExplosive* this, ZExplosive* src);     // the jump target's RET 4; EAX = the callee's EAX
//
// Copies, in this order (plain integer moves, no x87): dword +0x1E, dword +0x22, byte +0x19, byte +0x18, word +0x3E, word +0x40, dword +0x32 (skipped when this+0x32 == src+0x32, i.e. src == this),
// dword +0x26, words +0x42 / +0x44 / +0x46, dword +0x3A, byte +0x1A, dword +0x54, byte +0x1B. Every load is done right before its store (src and this may overlap, as in the original).
// Then `mov [esp+4],eax` (EAX = src, i.e. the same value the argument slot already holds) and `jmp 0x0043C870` with ECX = this: a TAIL CALL, so the callee's RET is ours and its EAX is the result.
// 0x0043C870 is `mov eax,[ecx]; jmp [eax+0x4c]` = ZGEOM vtable slot 19 (0x0043BEA0 for ZExplosive, the only class of this hierarchy; it is `RET 4`, one stack argument = src). That function loads
// EAX itself before anything else, so EAX never depends on the caller's EAX and no entryEax is needed.
// Verified in the function lab (tests/lab/ZExplosive_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZExplosive_vf111(void* self, void* /*edx*/, void* src) {
    wr<uint32_t>(self, 0x1E, rd<uint32_t>(src, 0x1E));
    wr<uint32_t>(self, 0x22, rd<uint32_t>(src, 0x22));
    wr<uint8_t>(self, 0x19, rd<uint8_t>(src, 0x19));
    wr<uint8_t>(self, 0x18, rd<uint8_t>(src, 0x18));
    wr<uint16_t>(self, 0x3E, rd<uint16_t>(src, 0x3E));
    wr<uint16_t>(self, 0x40, rd<uint16_t>(src, 0x40));
    if (static_cast<uint8_t*>(self) + 0x32 != static_cast<uint8_t*>(src) + 0x32)
        wr<uint32_t>(self, 0x32, rd<uint32_t>(src, 0x32));
    wr<uint32_t>(self, 0x26, rd<uint32_t>(src, 0x26));
    wr<uint16_t>(self, 0x42, rd<uint16_t>(src, 0x42));
    wr<uint16_t>(self, 0x44, rd<uint16_t>(src, 0x44));
    wr<uint16_t>(self, 0x46, rd<uint16_t>(src, 0x46));
    wr<uint32_t>(self, 0x3A, rd<uint32_t>(src, 0x3A));
    wr<uint8_t>(self, 0x1A, rd<uint8_t>(src, 0x1A));
    wr<uint32_t>(self, 0x54, rd<uint32_t>(src, 0x54));
    wr<uint8_t>(self, 0x1B, rd<uint8_t>(src, 0x1B));
    return h2::callThis<uint32_t>(0x0043C870, self, src);
}

} // namespace h2::impl
