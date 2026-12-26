// Differential test: CBlankScreenCamera_Save (0x004E9BA0). 0x004C4D20 (base Save, __thiscall, one stack argument, RET 4) is mocked with a result whose AL is 0 about half of the time (both paths
// driven), 0x0042BDC0 (operator<<, __thiscall, one stack argument, RET 4) with random full-EAX results. The three unaligned dwords at this+0x8E/0x92/0x96 are random, so the argument of each
// 0x0042BDC0 call is checked. EAX (the early r0, or (r3 & 0xFFFFFF00) | 1) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CBlankScreenCamera_Save.cpp"

LAB_TEST(0x004E9BA0, 72, CBlankScreenCamera_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004E9BA0;
    lab::CallMocks cm;
    cm.mock(0x004C4D20, (void*)&lab::MockBool<0x004C4D20, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004E9BA9, 0x004E9BC0, 0x004E9BCE, 0x004E9BDC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t ar[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ar, sizeof ar);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ar, sizeof ar);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ar); }, [&] { return h2::impl::CBlankScreenCamera_Save(self, nullptr, ar); });
    }
}
