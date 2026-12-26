// Differential test: ZWINOBJ_vf147 (0x004BA0E0) against the original code, with a mock vtable for slot 137.
#include "lab.h"
#include "../../src/ui/ZWINOBJ_vf147.cpp"

LAB_TEST(0x004BA0E0, 28, ZWINOBJ_vf147) {
    typedef uint32_t(__thiscall * Fn)(void*);   // EAX = this->0x1C when >= 7, else the result of the vf137 call
    const Fn original = (Fn)0x004BA0E0;
    lab::MockVT vt;
    vt.set(137, (void*)&lab::MockU32<137, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.below(4);
        lab::put32(self, 0x1C, (k == 0) ? c.rng.u32() : c.rng.below(10));   // 0..9 (the boundary 7 included), sometimes a huge value
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJ_vf147(self, nullptr); });
    }
}
