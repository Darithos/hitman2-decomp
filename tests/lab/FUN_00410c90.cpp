// Differential test: FUN_00410c90 (0x00410C90) against the original code. Writes 0 through its second stack argument and returns that pointer (full EAX compared; the block
// holding the target dword is part of the Scene, so the store is compared too).
#include "lab.h"
#include "../../src/engine/FUN_00410c90.cpp"

LAB_TEST(0x00410C90, 13, FUN_00410c90) {
    typedef uint32_t*(__thiscall * Fn)(void*, uint32_t, uint32_t*);
    const Fn original = (Fn)0x00410C90;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        uint32_t* out = reinterpret_cast<uint32_t*>(blk + c.rng.below(15) * 4);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, out); }, [&] { return h2::impl::FUN_00410c90(self, nullptr, a, out); });
    }
}
