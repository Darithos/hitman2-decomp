// Differential test: FUN_00415b40 (0x00415B40) against the original code: `mov eax,[ecx+0x194C] ; ret` (full EAX).
#include "lab.h"
#include "../../src/engine/FUN_00415b40.cpp"

LAB_TEST(0x00415B40, 7, FUN_00415b40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00415B40;
    alignas(16) uint8_t self[0x1A00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00415b40(self, nullptr); });
    }
}
