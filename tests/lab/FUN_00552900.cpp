// Differential test: FUN_00552900 (0x00552900, bounded read from a stream object with rep movsd/movsb) against the original code. No call is made, so nothing is mocked.
// The object (position, size, data from +8) and the destination buffer are Scene blocks: the post-state compare covers the copied bytes and the advanced position. Driven: count
// 0..0x40 (all four tail lengths of count & 3, count = 0), size = pos + count exactly (the `jbe` boundary), size one short, size far larger or smaller, and destinations that
// overlap the object itself (inside the data area, and at the header so that the position is overwritten by the copy before it is re-read).
// Not driven: a wrapping `pos + count` (it would copy ~4 GB in the original and in ours).
#include "lab.h"
#include "../../src/engine/FUN_00552900.cpp"

LAB_TEST(0x00552900, 64, FUN_00552900) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00552900;
    alignas(16) uint8_t self[0x200], dstbuf[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dstbuf, sizeof dstbuf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dstbuf, sizeof dstbuf);
        const uint32_t pos = c.rng.below(0x41);
        const uint32_t count = c.rng.below(0x41);
        uint32_t size;
        switch (c.rng.below(6)) {
            case 0: size = pos + count; break;                              // exactly enough
            case 1: size = pos + count - 1u; break;                         // one short (when count = 0 and pos = 0 this is a huge size: still a pass, fine)
            case 2: size = pos + count + 1u + c.rng.below(8); break;
            case 3: size = c.rng.below(0x80); break;                        // small size: mostly fails, sometimes passes
            case 4: size = c.rng.u32(); break;                              // random: nearly always passes on the unsigned compare when large
            default: size = pos + count + 0x100u; break;
        }
        lab::put32(self, 0, pos);
        lab::put32(self, 4, size);
        void* dst = dstbuf + c.rng.below(0x40);
        switch (c.rng.below(5)) {
            case 0: dst = self + 8 + pos + c.rng.below(8); break;           // overlaps the source forwards
            case 1: dst = self + c.rng.below(0x10); break;                  // inside / on the header (position and size overwritten by the copy)
            case 2: dst = self + 8 + (pos > 8 ? pos - c.rng.below(8) : 0); break;   // overlaps the source backwards
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst, count); }, [&] { return h2::impl::FUN_00552900(self, nullptr, dst, count); });
    }
}
