// Differential test: ZGEOM_vf046 (0x0043D240) against the original code.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf046.cpp"

LAB_TEST(0x0043D240, 41, ZGEOM_vf046) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                          // EAX = the flags dword at +0x14 (callers use it)
    const Fn original = (Fn)0x0043D240;
    alignas(16) uint8_t obj[0x30];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::put32(obj, 0x14, (c.rng.u32() & 0xFFFFFF00u) | c.rng.below(256));     // every combination of the low flag bits
        uint32_t arg = c.rng.u32();
        if (c.rng.coin()) arg &= ~0xFFu;                                          // low byte zero, upper bytes random: only AL counts
        sc.save();
        const uint32_t ro = lab::Orig(c, [&] { return original(obj, arg); });
        sc.keepOrig();
        const uint32_t rm = h2::impl::ZGEOM_vf046(obj, nullptr, (uint8_t)arg);
        c.eq32(ro, rm, "returns the flags dword");
        sc.compare(c, "post-state");
    }
}
