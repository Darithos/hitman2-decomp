// Differential test: FUN_00555850 (0x00555850, __thiscall, RET 4) against the original code. The index is driven around the signed count at this+0x1C (count-1, count, count+1, negative,
// INT_MIN/INT_MAX), the base pointer at this+0x20 is random; EAX is compared in full (0 on the out-of-range path).
#include "lab.h"
#include "../../src/engine/FUN_00555850.cpp"

LAB_TEST(0x00555850, 28, FUN_00555850) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x00555850;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        int32_t cnt = (int32_t)c.rng.below(64);
        if (i % 7 == 0) cnt = (int32_t)c.rng.u32();
        lab::put32(self, 0x1C, (uint32_t)cnt);
        int32_t idx;
        switch (i % 8) {
            case 0: idx = cnt; break;
            case 1: idx = cnt - 1; break;
            case 2: idx = cnt + 1; break;
            case 3: idx = -(int32_t)c.rng.below(100); break;
            case 4: idx = (int32_t)0x80000000; break;
            case 5: idx = 0x7FFFFFFF; break;
            case 6: idx = (int32_t)c.rng.below(70); break;
            default: idx = (int32_t)c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_00555850(self, nullptr, idx); });
    }
}
