// Differential test: CWaypointFollow_Save (0x0050D960, thiscall, one stack argument (the save stream), RET 4). The full EAX is compared: AL = 1 over the upper 24 bits of the last stream call's result
// (the mocks return random full dwords; the real callees return the stream). Direct mocks (all thiscall, one stack argument, ECX = stream): 0x0042BE80 / 0x0042BEC0 / 0x0042BFF0 (a pointer),
// 0x0042BDC0 / 0x0042BE00 (a value). The mock log carries ECX and the argument of each of the 18 calls in order; the post-state covers [this+8] (bit 6 cleared). [this+0x19A] takes 0, 1, 2 and random values.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CWaypointFollow_Save.cpp"

LAB_TEST(0x0050D960, 313, CWaypointFollow_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0050D960;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, void*>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, void*>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, void*>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x0050D99F, 0x0050D9AA, 0x0050D9B8, 0x0050D9C6, 0x0050D9D4, 0x0050D9E2, 0x0050D9F0, 0x0050D9FE, 0x0050DA0C,
              0x0050DA1A, 0x0050DA28, 0x0050DA36, 0x0050DA44, 0x0050DA4C, 0x0050DA5C, 0x0050DA6C, 0x0050DA7C, 0x0050DA8C});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t k = c.rng.below(5);
        if (k < 3) lab::put32(self, 0x19A, k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CWaypointFollow_Save(self, nullptr, stream); });
    }
}
