// Differential test: FUN_0059bed0 (0x0059BED0) against the original code. TRUE register convention: ECX = this, EDX = the first stored value, two stack arguments (RET 8). EAX = the first
// stack argument (compared in full); three dwords written.
#include "lab.h"
#include "../../src/engine/FUN_0059bed0.cpp"

LAB_TEST(0x0059BED0, 19, FUN_0059bed0) {
    typedef uint32_t(__fastcall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059BED0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::FUN_0059bed0(self, a, b, d); });
    }
}
