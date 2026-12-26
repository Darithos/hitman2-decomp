// Differential test: FUN_005eade0 (0x005EADE0, __thiscall, no argument, plain RET) against the original code: `xor eax,eax ; inc eax ; ret` -> EAX = 1 in full (the caller's EAX is junk at the call).
#include "lab.h"
#include "../../src/engine/FUN_005eade0.cpp"

LAB_TEST(0x005EADE0, 4, FUN_005eade0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EADE0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005eade0(self, nullptr); });
    }
}
