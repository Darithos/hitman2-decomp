// Differential test: ZHITMAN2_vf284 (0x0051E670) against the original code. Two tail jumps (0x0051E67A -> 0x0051E5F0, 0x0051E67F -> 0x004824B0), chosen by the byte at
// this+0x125E; both sites are rewritten to mocks that log ECX and return a scripted full EAX. Compared: full EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf284.cpp"

LAB_TEST(0x0051E670, 20, ZHITMAN2_vf284) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051E670;
    lab::CallMocks cm;
    cm.mock(0x0051E5F0, (void*)&lab::MockU32<0x0051E5F0>::fn);
    cm.mock(0x004824B0, (void*)&lab::MockU32<0x004824B0>::fn);
    cm.sites({0x0051E67A, 0x0051E67F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        if (i % 64 == 0) lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.below(4);
        self[0x125E] = (k == 0) ? 0 : (k == 1) ? 1 : (k == 2) ? 0x80 : (uint8_t)c.rng.u32();      // zero / non-zero (incl. only the top bit set)
        lab::put32(self, 0x125E, (lab::get32(self, 0x125E) & 0xFFFFFF00u) | self[0x125E]);         // upper bytes: junk that must not count
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf284(self, nullptr); });
    }
}
