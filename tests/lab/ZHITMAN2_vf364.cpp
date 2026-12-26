// Differential test: ZHITMAN2_vf364 (0x0051F5E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) points into a 0x3000-byte arena; `this` is either placed so that
// this+0xD7A == sys+0x38 (the alias case: the dword copy is skipped) or is a separate block. 0x0051DE70 (only AL tested, junk in the upper bits) and 0x0045EDA0 are mocked. EAX = sys+0x38.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf364.cpp"

LAB_TEST(0x0051F5E0, 50, ZHITMAN2_vf364) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051F5E0;
    lab::CallMocks cm;
    cm.mock(0x0051DE70, (void*)&lab::MockBool<0x0051DE70>::fn);                  // __thiscall, no stack args; AL = 0/1, upper EAX bits random
    cm.mock(0x0045EDA0, (void*)&lab::MockU32<0x0045EDA0>::fn);                   // __thiscall, no stack args, result ignored
    cm.sites({0x0051F5EA, 0x0051F5F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x3000];                                          // sys block at arena+0x1000 (0x2000 bytes)
    alignas(16) uint8_t other[0x1200];                                          // a separate `this`
    uint8_t* const sysBlk = arena + 0x1000;
    uint8_t* const aliasSelf = sysBlk + 0x38 - 0xD7A;                           // aliasSelf + 0xD7A == sysBlk + 0x38
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(other, sizeof other);
    sc.globalPtr(0x006A8C64, sysBlk, 0);                                        // the block is part of the arena region
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, other, sizeof other);
        uint8_t* self = c.rng.below(4) == 0 ? aliasSelf : other;
        if (c.rng.below(8) == 0) self = aliasSelf + (int)c.rng.below(9) - 4;      // near misses (this+0xD7A != sys+0x38 by a few bytes, overlapping dwords)
        if (self < arena) self = other;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf364(self, nullptr); });
    }
}
