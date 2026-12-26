// Differential test: FUN_005dc720 (0x005DC720, `mov eax,[ecx+0x20] ; ret`) against the original code: EAX = the dword at this+0x20 (full EAX compared).
#include "lab.h"
#include "../../src/engine/FUN_005dc720.cpp"

LAB_TEST(0x005DC720, 4, FUN_005dc720) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DC720;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dc720(self, nullptr); });
    }
}
