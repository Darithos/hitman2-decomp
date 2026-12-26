// Differential test: FUN_005ed050 (0x005ED050) against the original code: base = [this+0xA269]; 0 when base == 0 or the argument is 0, else base + argument. All three paths are driven
// (base zero about a quarter of the time, the argument zero about a quarter of the time); the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ed050.cpp"

LAB_TEST(0x005ED050, 31, FUN_005ed050) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005ED050;
    alignas(16) uint8_t self[0xA280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0xA269, 0);
        else if (c.rng.below(4) == 0) lab::put32(self, 0xA269, 0xFFFFFFFFu);
        uint32_t a = c.rng.u32();
        if (c.rng.below(4) == 0) a = 0;
        else if (c.rng.below(8) == 0) a = 1;
        else if (c.rng.below(8) == 0) a = 0x80000000u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ed050(self, nullptr, a); });
    }
}
