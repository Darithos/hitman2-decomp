// Differential test: LINKSORTTIMEPRIOREFTAB_GetSort (0x005AFBA0): `eax = [ecx+0x18]; ecx = [esp+4]; lea eax,[ecx+eax*4-0x10]; ret 4` (__thiscall, one stack argument, EAX = an address computed
// modulo 2^32). The element pointer and the element size are fully random (including values that wrap): the element is never dereferenced. EAX compared in full.
#include "lab.h"
#include "../../src/engine/LINKSORTTIMEPRIOREFTAB_GetSort.cpp"

LAB_TEST(0x005AFBA0, 14, LINKSORTTIMEPRIOREFTAB_GetSort) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AFBA0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x18, c.rng.below(20));
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::LINKSORTTIMEPRIOREFTAB_GetSort(self, nullptr, ref); });
    }
}
