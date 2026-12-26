// Differential test: FUN_005289f0 (0x005289F0): `mov eax,[ecx+4] ; mov al,[eax+0x11E0] ; ret`. EAX = (owner & 0xFFFFFF00) | byte: the owner pointer is placed at a random small offset into a 256-aligned
// block so its low byte varies (a reimplementation that returned only the byte, or the whole dword loaded, would differ); the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005289f0.cpp"

LAB_TEST(0x005289F0, 10, FUN_005289f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005289F0;
    alignas(256) static uint8_t owner[0x1400];
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 4, owner + c.rng.below(0x100));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005289f0(self, nullptr); });
    }
}
