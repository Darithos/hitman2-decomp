// Differential test: FUN_00598bc0 (0x00598BC0, __thiscall, one stack argument, RET 4) against the original code. No calls, no globals: the post-state of the object block
// (+0x44 = the argument, +0x48 byte and +0x49 dword cleared, neighbours untouched) and EAX (= this, two different objects) are compared.
#include "lab.h"
#include "../../src/engine/FUN_00598bc0.cpp"

LAB_TEST(0x00598BC0, 20, FUN_00598bc0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00598BC0;
    alignas(16) uint8_t obj[2][0x60];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00598bc0(self, nullptr, a); });
    }
}
