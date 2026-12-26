// Differential test: FUN_00429a60 (0x00429A60) against the original code. __thiscall, two stack arguments (RET 8). Both direct callees are mocked with RET 12 (three stack arguments, read in
// their asm): 0x00429C90 at 0x00429A74 and 0x00429DA0 at 0x00429A8C; each logs ECX = this and (a1, a2, 1) and returns a random FULL EAX (bit 0 decides the branches). EAX = (the last callee's
// result & 0xFFFFFF00) | AL, compared in all 32 bits: the upper bits must come from the second callee on the second path and from the first on the first path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429a60.cpp"

LAB_TEST(0x00429A60, 64, FUN_00429a60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00429A60;
    lab::CallMocks cm;
    cm.mock(0x00429C90, (void*)&lab::MockU32<0x00429C90, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00429DA0, (void*)&lab::MockU32<0x00429DA0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00429A74, 0x00429A8C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00429a60(self, nullptr, a1, a2); });
    }
}
