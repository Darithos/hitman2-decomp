// Differential test: FUN_0042a7e0 (0x0042A7E0) against the original code. __thiscall, no stack argument, plain RET; stores the vtable 0x0063F650 at this+0 and 0 at this+4; EAX = this, all of EAX.
#include "lab.h"
#include "../../src/engine/FUN_0042a7e0.cpp"

LAB_TEST(0x0042A7E0, 16, FUN_0042a7e0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042A7E0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042a7e0(self, nullptr); });
    }
}
