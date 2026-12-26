// Differential test: FUN_0055fc40 (0x0055FC40, plain RET, thiscall without arguments): nine constant dword stores into the object, EAX = 0. No calls, no globals.
#include "lab.h"
#include "../../src/engine/FUN_0055fc40.cpp"

LAB_TEST(0x0055FC40, 81, FUN_0055fc40) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x0055FC40;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0055fc40(self, nullptr); });
    }
}
