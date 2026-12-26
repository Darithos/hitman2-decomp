// Differential test: ZSaveGame_op6_0042BEC0 (0x0042BEC0) against the original code, with a mock vtable that logs the bytes it is asked to write.
#include "lab.h"
#include "../../src/game/ZSaveGame_op6_0042BEC0.cpp"

LAB_TEST(0x0042BEC0, 23, ZSaveGame_op6_0042BEC0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0042BEC0;
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);
    alignas(16) uint8_t self[0x40], src[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZSaveGame_op6_0042BEC0(self, nullptr, src); });
    }
}
