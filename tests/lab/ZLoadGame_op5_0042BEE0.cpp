// Differential test: ZLoadGame_op5_0042BEE0 (0x0042BEE0) against the original code, with a mock vtable that fills the destination with scripted bytes.
#include "lab.h"
#include "../../src/game/ZLoadGame_op5_0042BEE0.cpp"

LAB_TEST(0x0042BEE0, 23, ZLoadGame_op5_0042BEE0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042BEE0;
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockBytesIn<6>::fn);
    alignas(16) uint8_t self[0x40], dst[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dst, sizeof dst);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZLoadGame_op5_0042BEE0(self, nullptr, dst); });
    }
}
