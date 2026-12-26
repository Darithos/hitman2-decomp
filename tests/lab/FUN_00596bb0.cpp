// Differential test: FUN_00596bb0 (0x00596BB0, `mov eax,[ecx+0x10] ; ret`, __thiscall getter) against the original code: full EAX compared, the object must be unchanged.
#include "lab.h"
#include "../../src/engine/FUN_00596bb0.cpp"

LAB_TEST(0x00596BB0, 4, FUN_00596bb0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00596BB0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00596bb0(self, nullptr); });
    }
}
