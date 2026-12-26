// Differential test: FUN_005bf870 (0x005BF870): this = {0x0065F614, (*block & 0xFFFFFF) - 4, block + 4, block + 4}; EAX = this. The block is a separate mock block, or this itself (the original writes
// the vtable first and reads the header afterwards, so the header is then 0x0065F614 & 0xFFFFFF). The header dword has random upper byte and sizes below 4 (negative remaining size).
#include "lab.h"
#include "../../src/engine/FUN_005bf870.cpp"

LAB_TEST(0x005BF870, 38, FUN_005bf870) {
    typedef void*(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005BF870;
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        if (c.rng.below(4) == 0) lab::put32(blk, 0, c.rng.below(8) | (c.rng.u32() & 0xFF000000u));
        const void* block = blk;
        if (c.rng.below(6) == 0) block = self;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, block); }, [&] { return h2::impl::FUN_005bf870(self, nullptr, block); });
    }
}
