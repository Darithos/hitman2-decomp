// Differential test: FUN_005d5300 (0x005D5300) against the original code: `mov ax,[0x006C69B0] ; ret` -- only AX is written, so EAX = (caller's EAX & 0xFFFF0000) | word. The original is entered
// with a chosen EAX (lab::EaxThunk); the same value is passed as `entryEax`; the full 32 bits are compared. The word global is a 2-byte fixture (randomised per case).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005d5300.cpp"

LAB_TEST(0x005D5300, 7, FUN_005d5300) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005D5300);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006C69B0, 2);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if ((i & 7) == 0) sc.setG<uint16_t>(0x006C69B0, 0);
        if ((i & 7) == 1) sc.setG<uint16_t>(0x006C69B0, 0xFFFF);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005d5300(self, k); });
    }
}
