// Differential test: ZScrollArea_vf215 (0x004C22A0) against the original code, including a source that overlaps this+0xA8 / +0xB0 / +0xB4.
#include "lab.h"
#include "../../src/engine/ZScrollArea_vf215.cpp"

LAB_TEST(0x004C22A0, 59, ZScrollArea_vf215) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004C22A0;
    lab::MockVT vt;
    vt.set(210, (void*)&lab::MockVoid<210, const void*>::fn);
    vt.set(211, (void*)&lab::MockU32<211>::fn);                    // its result is what the function returns in EAX
    alignas(16) uint8_t self[0xC8], obj[0x40], src[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0xA8, (c.rng.below(3) == 0) ? nullptr : obj);
        const uint8_t* s = src;                                    // a separate source, or one overlapping the destination fields
        if (c.rng.below(4) == 0) s = self + 0xA4 + 4 * (int)c.rng.below(5);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); }, [&] { return h2::impl::ZScrollArea_vf215(self, nullptr, s); });
    }
}
