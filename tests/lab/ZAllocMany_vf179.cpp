// Differential test: ZAllocMany_vf179 (0x00422720) against the original code. `lea eax,[ecx+0x34]`: EAX = this+0x34 (an address, not a load), object untouched.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf179.cpp"

LAB_TEST(0x00422720, 4, ZAllocMany_vf179) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00422720;
    alignas(16) uint8_t blk[0x80];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* self = blk + c.rng.below(0x40);                       // any this value (also unaligned): the result must be this+0x34
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAllocMany_vf179(self, nullptr); });
    }
}
