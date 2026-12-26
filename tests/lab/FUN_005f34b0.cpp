// Differential test: FUN_005f34b0 (0x005F34B0, `mov eax,1 ; ret 0x10`) against the original code. Four stack arguments popped (RET 0x10), none read; random
// ECX / EDX / arguments; the full EAX is compared (a wrong pop count would unbalance the caller's stack and crash or corrupt the run).
#include "lab.h"
#include "../../src/engine/FUN_005f34b0.cpp"

LAB_TEST(0x005F34B0, 8, FUN_005f34b0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005F34B0;
    alignas(16) uint8_t pad[0x10];
    lab::Scene sc;
    sc.add(pad, sizeof pad);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, pad, sizeof pad);
        const uint32_t e1 = c.rng.u32(), e2 = c.rng.u32();
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32(), f = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e1, e2, a, b, d, f); },
                  [&] { return h2::impl::FUN_005f34b0(nullptr, nullptr, a, b, d, f); });
    }
}
