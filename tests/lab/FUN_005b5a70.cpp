// Differential test: FUN_005b5a70 (0x005B5A70, `or eax,-1 ; ret 0xc`) against the original code. Three stack arguments popped (RET 0xC), none read; random
// ECX / EDX / arguments; the full EAX is compared (a wrong pop count would unbalance the caller's stack and crash or corrupt the run).
#include "lab.h"
#include "../../src/engine/FUN_005b5a70.cpp"

LAB_TEST(0x005B5A70, 6, FUN_005b5a70) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B5A70;
    alignas(16) uint8_t pad[0x10];
    lab::Scene sc;
    sc.add(pad, sizeof pad);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, pad, sizeof pad);
        const uint32_t e1 = c.rng.u32(), e2 = c.rng.u32(), a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e1, e2, a, b, d); }, [&] { return h2::impl::FUN_005b5a70(nullptr, nullptr, a, b, d); });
    }
}
