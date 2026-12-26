// Differential test: FUN_00429f70 (0x00429F70) against the original code. __thiscall with ONE (unused) stack argument (RET 4). The direct call 0x005C1BA0 (__thiscall, no stack argument, plain RET;
// mocked at 0x00429F76) gets ECX = the unaligned dword at this+0x2D and returns a pointer into one of two record blocks, or null (the 0 path). The function stores 0 and 1 into the record and
// returns (record - [this+0x1D]) >> 2 (logical shift) in full EAX; the unused argument is varied to prove it is ignored.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429f70.cpp"

LAB_TEST(0x00429F70, 42, FUN_00429f70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00429F70;
    lab::CallMocks cm;
    cm.mock(0x005C1BA0, (void*)&lab::MockPtr<0x005C1BA0>::fn);
    cm.sites({0x00429F76});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t sub[0x20];
    alignas(16) uint8_t recA[0x20];
    alignas(16) uint8_t recB[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(recA, sizeof recA);
    sc.add(recB, sizeof recB);
    lab::g_retPtrs = {nullptr, recA, recB, recA + 8};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, recA, sizeof recA);
        lab::fill(c.rng, recB, sizeof recB);
        lab::putp(self, 0x2d, sub);                                   // unaligned pointer field
        if (c.rng.below(4) == 0) lab::put32(self, 0x1d, (uint32_t)(uintptr_t)recA);    // difference 0 / small
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return h2::impl::FUN_00429f70(self, nullptr, unused); });
    }
    lab::g_retPtrs.clear();
}
