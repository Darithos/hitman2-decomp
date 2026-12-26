// Differential test: FUN_0046ce50 (0x0046CE50, __thiscall getter, plain RET; vtable-only) against the original code. EAX = the dword at this+0x10, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0046ce50.cpp"

LAB_TEST(0x0046CE50, 4, FUN_0046ce50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046CE50;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0046ce50(self, nullptr); });
    }
}
