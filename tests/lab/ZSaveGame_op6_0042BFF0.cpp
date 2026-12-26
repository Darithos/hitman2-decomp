// Differential test: ZSaveGame_op6_0042BFF0 (0x0042BFF0) against the original code, with a mock vtable for the virtual call.
#include "lab.h"
#include "../../src/game/ZSaveGame_op6_0042BFF0.cpp"

LAB_TEST(0x0042BFF0, 21, ZSaveGame_op6_0042BFF0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042BFF0;
    lab::MockVT vt;
    vt.set(8, (void*)&lab::MockVoid<8, void*>::fn);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZSaveGame_op6_0042BFF0(self, nullptr, obj); });
    }
}
