// Differential test: FUN_00527eb0 (0x00527EB0): `mov eax,8 ; ret`. ECX / stack are not read; the full EAX (8) is compared with a junk ECX.
#include "lab.h"
#include "../../src/engine/FUN_00527eb0.cpp"

LAB_TEST(0x00527EB0, 6, FUN_00527eb0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00527EB0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00527eb0(self, nullptr); });
    }
}
