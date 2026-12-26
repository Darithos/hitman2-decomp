// Differential test: FUN_00462ff0 (0x00462FF0, __thiscall, no argument, plain RET) against the original code: returns the (unaligned) dword at this+0x1AF. EAX is compared in full;
// the object is compared after the call (nothing is written).
#include "lab.h"
#include "../../src/engine/FUN_00462ff0.cpp"

LAB_TEST(0x00462FF0, 7, FUN_00462ff0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00462FF0;
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00462ff0(self, nullptr); });
    }
}
