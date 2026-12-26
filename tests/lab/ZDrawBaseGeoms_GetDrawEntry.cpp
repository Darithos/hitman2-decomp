// Differential test: ZDrawBaseGeoms_GetDrawEntry (0x00618C80) against the original code (__thiscall, one stack argument, RET 4): returns this + 0x1FF8 + 0x3C * ((uint16_t)geom[0x5A] & 0x7FFF).
// The word at geom+0x5A is driven through 0, 0x7FFF, 0x8000, 0xFFFF and random values (bit 15 set and clear); `this` is random-valued (the function only does arithmetic on it), the full EAX is compared.
// The 0x13 NOP bytes inside the queue size (between the `jmp` and its target) are padding, not instructions.
#include "lab.h"
#include "../../src/engine/ZDrawBaseGeoms_GetDrawEntry.cpp"

LAB_TEST(0x00618C80, 54, ZDrawBaseGeoms_GetDrawEntry) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00618C80;
    alignas(16) uint8_t geom[0x80];
    lab::Scene sc;
    sc.add(geom, sizeof geom);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, geom, sizeof geom);
        static const uint16_t k[] = {0, 1, 0x7FFF, 0x8000, 0x8001, 0xFFFF, 0x1234};
        if (c.rng.below(2) == 0) { const uint16_t v = k[c.rng.below(7)]; memcpy(geom + 0x5A, &v, 2); }
        void* const self = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom); }, [&] { return h2::impl::ZDrawBaseGeoms_GetDrawEntry(self, nullptr, geom); });
    }
}
