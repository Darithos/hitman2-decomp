// Differential test: ZHITMAN2_vf233 (0x0051F460, 114 bytes: the Ghidra body of 87 bytes stops before the final call). Tag compare on a1 with 0x00521900 / 0x00472230 and an
// all-zero payload test on a2..a4 (each combination driven: tag + zero payload, tag + one non-zero dword at each position, other tag, zero, random).
// The call 0x00470530 (__stdcall, 4 stack dwords, RET 0x10) is mocked at its call site 0x0051F4C7: the log shows all four arguments in order, its scripted full EAX must come back.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf233.cpp"

namespace {
uint32_t __stdcall M470530(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x00470530u, nullptr, a1, a2, a3, a4);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0051F460, 114, ZHITMAN2_vf233) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051F460;
    lab::CallMocks cm;
    cm.mock(0x00470530, (void*)&M470530);
    cm.sites({0x0051F4C7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kTag[] = {0x00521900u, 0x00472230u, 0u, 1u, 0x00521901u, 0x0047222Fu, 0xFFFFFFFFu};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a[4];
        a[0] = (c.rng.below(4) == 0) ? c.rng.u32() : kTag[c.rng.below(sizeof kTag / sizeof kTag[0])];
        for (int k = 1; k < 4; ++k) a[k] = (c.rng.below(3) != 0) ? 0u : c.rng.u32();
        switch (c.rng.below(6)) {                                                   // force the interesting payload shapes
            case 0: a[1] = a[2] = a[3] = 0; break;
            case 1: a[1] = a[2] = a[3] = 0; a[1 + c.rng.below(3)] = 1u + c.rng.below(5); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3]); }, [&] { return h2::impl::ZHITMAN2_vf233(self, nullptr, a[0], a[1], a[2], a[3]); });
    }
}
