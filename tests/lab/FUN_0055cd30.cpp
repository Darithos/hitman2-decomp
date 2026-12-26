// Differential test: FUN_0055cd30 (0x0055CD30, thiscall, no argument, plain RET) against the original code. No call, no global: `this` is a random 0x200-byte block,
// the post-state of the whole block (the 66 layout dwords and every byte around them) and the full EAX (0x19) are compared.
#include "lab.h"
#include "../../src/engine/FUN_0055cd30.cpp"

LAB_TEST(0x0055CD30, 511, FUN_0055cd30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0055CD30;
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0055cd30(self, nullptr); });
    }
}
