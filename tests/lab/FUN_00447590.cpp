// Differential test: FUN_00447590 (0x00447590) against the original code: `mov eax,[ecx+0xE8] ; ret` (__thiscall getter, no argument). The full EAX is compared; the object is
// random bytes and the post-state is compared (nothing may be written).
#include "lab.h"
#include "../../src/engine/FUN_00447590.cpp"

LAB_TEST(0x00447590, 7, FUN_00447590) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00447590;
    alignas(16) uint8_t self[0x110];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00447590(self, nullptr); });
    }
}
