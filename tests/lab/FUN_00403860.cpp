// Differential test: FUN_00403860 (0x00403860, __thiscall, no argument): `lea eax,[ecx+0xac] ; ret` against the original code. EAX = this + 0xAC compared in full for several different
// `this` pointers (a block's start and interior offsets); the function touches no memory.
#include "lab.h"
#include "../../src/engine/FUN_00403860.cpp"

LAB_TEST(0x00403860, 7, FUN_00403860) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00403860;
    alignas(16) uint8_t blk[0x100];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* const self = blk + (c.rng.u32() % 0x40);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00403860(self, nullptr); });
    }
}
