// Differential test: FUN_0046ce20 (0x0046CE20, __thiscall, one stack argument, RET 4; vtable-only) against the original code. [this+8] += a (wrap-around), EAX = a (full).
#include "lab.h"
#include "../../src/engine/FUN_0046ce20.cpp"

LAB_TEST(0x0046CE20, 15, FUN_0046ce20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046CE20;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        if (i % 4 == 0) a = (i % 8 == 0) ? 0u : 0u - lab::get32(self, 8);       // zero / exact cancellation to 0 / wrap
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0046ce20(self, nullptr, a); });
    }
}
