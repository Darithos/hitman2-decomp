// Differential test: ZWINOBJSPRITEHOLDER_vf022 (0x005AE350) against the original code, with a mock vtable for slot 23.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf022.cpp"

LAB_TEST(0x005AE350, 22, ZWINOBJSPRITEHOLDER_vf022) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AE350;
    lab::MockVT vt;
    vt.set(23, (void*)&lab::MockPtr<23, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], a[0x10], b[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    lab::g_retPtrs = {nullptr, a, b};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::putp(self, 0, vt.slot);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf022(self, nullptr, key); });
    }
}
