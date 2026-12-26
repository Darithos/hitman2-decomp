// Differential test: FUN_005dc050 (0x005DC050, __thiscall, no argument, plain RET) against the original code: [this] = 0, byte [this+4] = 0, EAX = this; the other bytes stay.
#include "lab.h"
#include "../../src/engine/FUN_005dc050.cpp"

LAB_TEST(0x005DC050, 13, FUN_005dc050) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DC050;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dc050(self, nullptr); });
    }
}
