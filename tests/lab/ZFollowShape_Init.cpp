// Differential test: ZFollowShape_Init (0x0049BCE0, __thiscall, two stack arguments (first unused, second = dbread passed to the base Init), RET 8) against the original code. Direct callee 0x0049BD90
// (RET 4, site 0x0049BCEB; mocked). Virtual: the geom at this+0x6E (slot 33: fills mat (36 bytes) and pos (12 bytes) through its two pointer arguments; slot 32: logs their CONTENTS, no stack
// address) and the group object at [[sys+0x98]+0xAD8] (slot 156, 3 stack args, RET 12: receiver family RET 12, see the source header). Everything lives in ONE arena block so that
// this+0x76 == g_pSysInterface+0x38 (the pointer compare `jz` path) can be driven: in half of the cases `this` sits at sys+0x38-0x76. this+0x88 equals 1 in a third of the cases.
// EAX = dword[this+0x88] (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFollowShape_Init.cpp"

namespace {
uint32_t* syd_bce0_p(uint32_t v) { return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(v)); }
uint32_t __fastcall syd_bce0_V33(void* self, void*, uint32_t mat, uint32_t pos) {
    lab::rec(33, self);
    for (unsigned i = 0; i < 9; ++i) syd_bce0_p(mat)[i] = lab::ret32();
    for (unsigned i = 0; i < 3; ++i) syd_bce0_p(pos)[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall syd_bce0_V32(void* self, void*, uint32_t mat, uint32_t pos) {
    lab::rec(32, self);
    for (unsigned i = 0; i < 9; ++i) lab::rec(0xD0 + i, nullptr, syd_bce0_p(mat)[i]);
    for (unsigned i = 0; i < 3; ++i) lab::rec(0xE0 + i, nullptr, syd_bce0_p(pos)[i]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0049BCE0, 169, ZFollowShape_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0049BCE0;
    lab::CallMocks cm;
    cm.mock(0x0049BD90, (void*)&lab::MockU32<0x0049BD90, uint32_t>::fn);
    cm.sites({0x0049BCEB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x4000];
    uint8_t* const sysp = arena + 0x400;                 // g_pSysInterface points here
    uint8_t* const eng = arena + 0x2000;                 // [sys+0x98]
    uint8_t* const grp = arena + 0x3200;                 // [eng+0xAD8]
    uint8_t* const geom = arena + 0x3300;                // [this+0x6E]
    uint8_t* const selfNA = arena + 0x1000;
    uint8_t* const selfAL = sysp + 0x38 - 0x76;
    lab::MockVT gvt, grpvt;
    gvt.set(33, (void*)&syd_bce0_V33);
    gvt.set(32, (void*)&syd_bce0_V32);
    grpvt.set(156, (void*)&lab::MockU32<156, uint32_t, uint32_t, uint32_t>::fn);
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.globalPtr(0x006A8C64, sysp, 0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const bool alias = c.rng.below(2) == 0;
        uint8_t* const self = alias ? selfAL : selfNA;
        lab::putp(sysp, 0x98, eng);
        lab::putp(eng, 0xAD8, grp);
        lab::putp(grp, 0, grpvt.slot);
        lab::putp(geom, 0, gvt.slot);
        lab::putp(self, 0x6E, geom);
        if (c.rng.below(3) == 0) lab::put32(self, 0x88, 1);
        const uint32_t unused = c.rng.u32(), rdr = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused, rdr); }, [&] { return h2::impl::ZFollowShape_Init(self, nullptr, unused, rdr); });
    }
}
