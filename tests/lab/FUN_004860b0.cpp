// Differential test: FUN_004860b0 (0x004860B0, `mov eax,[ecx+6] ; ret`, an unaligned dword getter) against the original. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_004860b0.cpp"

LAB_TEST(0x004860B0, 4, FUN_004860b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004860B0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004860b0(self, nullptr); });
    }
}
