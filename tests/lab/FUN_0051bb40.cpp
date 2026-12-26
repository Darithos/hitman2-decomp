// Differential test: FUN_0051bb40 (0x0051BB40) against the original code (__thiscall, no argument, plain RET). `xor al,al` writes only AL: EAX = (entry EAX & 0xFFFFFF00), compared in full
// with a random entry EAX (EaxThunk). The two byte stores are compared as memory.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0051bb40.cpp"

LAB_TEST(0x0051BB40, 15, FUN_0051bb40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0051BB40);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051bb40(self, k); });
    }
}
