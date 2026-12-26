// Differential test: FUN_004fc1a0 (0x004FC1A0, `mov eax,2 ; ret 4`) against the original code. __thiscall, one stack argument (popped by the RET 4: the stack balance is part of the test),
// random `this` and argument; the full EAX (2) is compared.
#include "lab.h"
#include "../../src/engine/FUN_004fc1a0.cpp"

LAB_TEST(0x004FC1A0, 8, FUN_004fc1a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004FC1A0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return h2::impl::FUN_004fc1a0(self, nullptr, id); });
    }
}
