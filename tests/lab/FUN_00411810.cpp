// Differential test: FUN_00411810 (0x00411810, `mov al,[ecx+0x45] ; ret`) against the original code. EAX bits 8..31 are the caller's EAX (lab::EaxThunk), full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00411810.cpp"

LAB_TEST(0x00411810, 4, FUN_00411810) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00411810);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00411810(self, k); });
    }
}
