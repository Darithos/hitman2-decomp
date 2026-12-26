// Differential test: ZGROUP_vf162 (0x004405C0) against the original code.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf162.cpp"

LAB_TEST(0x004405C0, 21, ZGROUP_vf162) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);    // EAX = the new flags (compared in full)
    const Fn original = (Fn)0x004405C0;
    alignas(16) uint8_t obj[0xC0];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t set = c.rng.u32(), clear = c.rng.below(5) == 0 ? set : c.rng.u32();      // overlapping masks: set wins
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, set, clear); }, [&] { return h2::impl::ZGROUP_vf162(obj, nullptr, set, clear); });
    }
}
