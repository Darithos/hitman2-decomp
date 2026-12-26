// Differential test: FUN_0046fcc0 (0x0046FCC0, __thiscall, one stack argument, RET 4) against the original code. No calls. The 16-byte record at this+0x3D is copied to dst; EAX = dst is compared in full.
// self and dst live in ONE block: dst is usually a separate region, but in a third of the cases it overlaps the source record at every byte shift from -15 to +15 (the copy is four sequential
// read/write pairs, so the overlapping results depend on the order), and in some cases it is `this` itself.
#include "lab.h"
#include "../../src/engine/FUN_0046fcc0.cpp"

LAB_TEST(0x0046FCC0, 36, FUN_0046fcc0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046FCC0;
    alignas(16) uint8_t blk[0x100];
    uint8_t* const self = blk;
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* dst = blk + 0x80 + (c.rng.u32() % 0x60);
        const uint32_t m = c.rng.u32() % 6;
        if (m == 0 || m == 1) dst = self + 0x3D + ((int)(c.rng.u32() % 31) - 15);                   // overlaps the source record
        else if (m == 2) dst = self + (c.rng.u32() % 0x20);                                           // inside / around the head of the object
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst); }, [&] { return h2::impl::FUN_0046fcc0(self, nullptr, dst); });
    }
}
