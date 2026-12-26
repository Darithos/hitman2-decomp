// Differential test: ZSaveGame_op6_0042BE40 (0x0042BE40) against the original code, with a mock vtable that logs the bytes it is asked to write.
#include "lab.h"
#include "../../src/game/ZSaveGame_op6_0042BE40.cpp"

LAB_TEST(0x0042BE40, 23, ZSaveGame_op6_0042BE40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042BE40;
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockBytesOut<4>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t lo = c.rng.u32(), hi = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lo, hi); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZSaveGame_op6_0042BE40(self, nullptr, lo, hi); });
    }
}
