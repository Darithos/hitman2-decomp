// Differential test: FUN_005f3eb0 (0x005F3EB0) against the original code: `mov eax,[esp+4] ; mov [ecx+0x18],eax ; ret 4`. EAX = a1 in full; the dword at this+0x18 is checked in the post-state.
#include "lab.h"
#include "../../src/engine/FUN_005f3eb0.cpp"

LAB_TEST(0x005F3EB0, 10, FUN_005f3eb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F3EB0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f3eb0(self, nullptr, a1); });
    }
}
