// Differential test: ZLNKOBJ_vf195 (0x0047E350) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf195.cpp"

LAB_TEST(0x0047E350, 41, ZLNKOBJ_vf195) {
    typedef uint32_t(__thiscall * Fn)(void*);   // EAX = leftover record cursor (a pointer into `arr`, the same buffer for both runs)
    const Fn original = (Fn)0x0047E350;
    alignas(16) uint8_t obj[0x40], arr[0x18 * 9 + 0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, arr, sizeof arr);
        lab::putp(obj, 0x1C, arr);
        const uint32_t n = c.rng.below(10);                        // 0 = the early-out; up to 9 records
        lab::put32(obj, 0x20, n);
        for (uint32_t r = 0; r < n; ++r)                           // make "both flag bits clear" common but not universal
            if (c.rng.coin()) arr[4 + 0x18 * r] &= 0xFC;
        sc.save();
        const uint32_t ro = lab::Orig(c, [&] { return original(obj); });
        sc.keepOrig();
        const uint32_t rm = h2::impl::ZLNKOBJ_vf195(obj, nullptr);
        c.eq32(ro - (uint32_t)(uintptr_t)arr, rm - (uint32_t)(uintptr_t)arr, "EAX = leftover cursor (offset into arr)");
        sc.compare(c, "post-state");
    }
}
