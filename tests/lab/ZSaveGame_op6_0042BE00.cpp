// Differential test: ZSaveGame_op6_0042BE00 (0x0042BE00) against the original code, with a mock vtable that logs the bytes it is asked to write.
#include "lab.h"
#include "../../src/game/ZSaveGame_op6_0042BE00.cpp"

LAB_TEST(0x0042BE00, 23, ZSaveGame_op6_0042BE00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042BE00;
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockBytesOut<4>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZSaveGame_op6_0042BE00(self, nullptr, value); });
    }
}
