// ZLNKWHANDS constructor -- 0x00480460 -- construct a ZLNKWHANDS in place (base ctor, two sub-objects, defaults, eight localised ids looked up through the engine object).
//
//   ZLNKWHANDS* __thiscall ZLNKWHANDS_ctor(ZLNKWHANDS* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
// 0x0046F6F0(this, a1, a2, a3);                         // base constructor (__thiscall, 3 stack args, RET 12)
// 0x0046F990(this+0x293, this);                         // sub-object ctor (RET 4)
// 0x0047FF60(this+0x30C, 0x11, this); 0x0047FF60(this+0x374, 0x15, this);     // sub-object ctors (RET 8)
// [this] = 0x0064AE10 (vtable);  floats 4.0f/10.0f/15.0f at 0x427/0x42B/0x42F; 1.0f at 0x413..0x423, 0x433, 0x437; zero bytes/dwords at 0x3DC 0x40D 0x40F 0x205 0x209 0x409 0x3DD..0x401 (dwords);
// then eight times: id = [ [0x006A8C64] + 0x98 ].0x004206E0(str, 0, 0x687898, line);   (__thiscall, 4 stack args, RET 16) stored as a WORD into this+0x287/0x289/0x28B/0x28D/0x28F/0x14B/0x291/0x285.
// The original also links an SEH frame (handler 0x62E408) into FS:[0] for the duration; it is not observable unless a callee throws, so it is not reproduced.
// Global read: 0x006A8C64 (pointer), re-read for each of the eight lookups (the original reloads it each time); the engine object is `[sys+0x98]`.
// Verified in the function lab (tests/lab/ZLNKWHANDS_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint16_t ZLNKWHANDS_ctor_lookup(uint32_t str, uint32_t line) {
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, eng, str, 0u, 0x00687898u, line));
}
} // namespace

void* __fastcall ZLNKWHANDS_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0046F6F0, self, a1, a2, a3);
    h2::callThis<uint32_t>(0x0046F990, s + 0x293, self);
    h2::callThis<uint32_t>(0x0047FF60, s + 0x30C, 0x11u, self);
    h2::callThis<uint32_t>(0x0047FF60, s + 0x374, 0x15u, self);
    h2::wr<uint32_t>(self, 0, 0x0064AE10u);
    h2::wr<uint32_t>(self, 0x427, 0x40800000u);
    h2::wr<uint32_t>(self, 0x42B, 0x41200000u);
    h2::wr<uint32_t>(self, 0x42F, 0x41700000u);
    h2::wr<uint8_t>(self, 0x3DC, 0);
    h2::wr<uint8_t>(self, 0x40D, 0);
    h2::wr<uint32_t>(self, 0x40F, 0);
    h2::wr<uint32_t>(self, 0x205, 0);
    h2::wr<uint32_t>(self, 0x209, 0);
    h2::wr<uint32_t>(self, 0x409, 0);
    h2::wr<uint32_t>(self, 0x413, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x417, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x41B, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x41F, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x423, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x433, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x437, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x3DD, 0);
    h2::wr<uint32_t>(self, 0x3E1, 0);
    h2::wr<uint32_t>(self, 0x3E5, 0);
    h2::wr<uint32_t>(self, 0x3E9, 0);
    h2::wr<uint32_t>(self, 0x3ED, 0);
    h2::wr<uint32_t>(self, 0x3F1, 0);
    h2::wr<uint32_t>(self, 0x3F5, 0);
    h2::wr<uint32_t>(self, 0x3F9, 0);
    h2::wr<uint32_t>(self, 0x3FD, 0);
    h2::wr<uint32_t>(self, 0x401, 0);
    h2::wr<uint16_t>(self, 0x287, ZLNKWHANDS_ctor_lookup(0x00687950u, 0xBDu));
    h2::wr<uint16_t>(self, 0x289, ZLNKWHANDS_ctor_lookup(0x00687940u, 0xBEu));
    h2::wr<uint16_t>(self, 0x28B, ZLNKWHANDS_ctor_lookup(0x00687934u, 0xBFu));
    h2::wr<uint16_t>(self, 0x28D, ZLNKWHANDS_ctor_lookup(0x00687924u, 0xC0u));
    h2::wr<uint16_t>(self, 0x28F, ZLNKWHANDS_ctor_lookup(0x00687910u, 0xC1u));
    h2::wr<uint16_t>(self, 0x14B, ZLNKWHANDS_ctor_lookup(0x00687900u, 0xC2u));
    h2::wr<uint16_t>(self, 0x291, ZLNKWHANDS_ctor_lookup(0x006878ECu, 0xC3u));
    h2::wr<uint16_t>(self, 0x285, ZLNKWHANDS_ctor_lookup(0x006878DCu, 0xC6u));
    return self;
}

} // namespace h2::impl
