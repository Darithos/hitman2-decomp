// Differential test: FUN_005fbd10 (0x005FBD10) against the original code (base constructor, __thiscall, no argument, plain RET): writes the vtable pointer 0x0066228C and [this+4] = 0,
// returns this in all of EAX.
#include "lab.h"
#include "../../src/engine/FUN_005fbd10.cpp"

LAB_TEST(0x005FBD10, 16, FUN_005fbd10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FBD10;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005fbd10(self, nullptr); });
    }
}
