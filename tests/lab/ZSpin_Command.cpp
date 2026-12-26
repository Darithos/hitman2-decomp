// Differential test: ZSpin_Command (0x004ADDB0, __thiscall, two stack arguments (command id word, unused), RET 8) against the original code. No direct calls. Virtual: this's slot 22 (1 stack arg,
// RET 4, mocked). Everything lives in ONE arena block so that `this+0x85 == g_pSysInterface+0x38` (the pointer compare `jz` path) can be driven: in half of the cases `this` is placed at
// sys+0x38-0x85. The ids driven: the word at this+0x72, the word at this+0x74 (also both equal), and a random one; bytes this+0x83 / 0x84 are zero in most cases. EAX = 0 on every path.
#include "lab.h"
#include "../../src/game/ZSpin_Command.cpp"

namespace {
uint32_t __fastcall syd_ddb0_V22(void* self, void*, uint32_t a) { lab::rec(22, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x004ADDB0, 137, ZSpin_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004ADDB0;
    alignas(16) uint8_t arena[0x4000];
    uint8_t* const sysp = arena + 0x400;                 // g_pSysInterface points here
    uint8_t* const selfNA = arena + 0x1000;              // `this`, not aliased
    uint8_t* const selfAL = sysp + 0x38 - 0x85;          // `this`: this+0x85 == sys+0x38
    lab::MockVT svt;
    svt.set(22, (void*)&syd_ddb0_V22);
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.globalPtr(0x006A8C64, sysp, 0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const bool alias = c.rng.below(2) == 0;
        uint8_t* const self = alias ? selfAL : selfNA;
        lab::putp(self, 0, svt.slot);
        if (c.rng.below(4) != 0) { self[0x83] = 0; self[0x84] = 0; }
        else if (c.rng.below(2) == 0) self[0x84] = 0;
        uint32_t id = c.rng.u32();
        switch (c.rng.below(5)) {
            case 0: id = (id & 0xFFFF0000u) | (lab::get32(self, 0x72) & 0xFFFFu); break;
            case 1: id = (id & 0xFFFF0000u) | (lab::get32(self, 0x74) & 0xFFFFu); break;
            case 2: lab::put32(self, 0x74, (lab::get32(self, 0x74) & 0xFFFF0000u) | (lab::get32(self, 0x72) & 0xFFFFu)); id = (id & 0xFFFF0000u) | (lab::get32(self, 0x72) & 0xFFFFu); break;   // both words equal
            default: break;
        }
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, unused); }, [&] { return h2::impl::ZSpin_Command(self, nullptr, id, unused); });
    }
}
