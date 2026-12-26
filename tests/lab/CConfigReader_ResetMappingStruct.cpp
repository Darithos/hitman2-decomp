// Differential test: CConfigReader_ResetMappingStruct (0x00406C50, __thiscall, one pointer argument, RET 4). No calls, no globals. `this` and `p` are separate random blocks (every untouched
// byte is compared too); in a quarter of the iterations p points inside the this-block to drive the write-order overlap (this+0x243/+0x247 vs p+0xA7/+0xAB). EAX = p compared in full.
#include "lab.h"
#include "../../src/engine/CConfigReader_ResetMappingStruct.cpp"

LAB_TEST(0x00406C50, 96, CConfigReader_ResetMappingStruct) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00406C50;
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t pblk[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pblk, sizeof pblk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pblk, sizeof pblk);
        void* p = pblk;
        if (c.rng.below(4) == 0) p = self + 0x100 + c.rng.below(0x100);
        if (c.rng.below(8) == 0) p = self + 0x243 - 0xA7 + (c.rng.below(5) == 0 ? 4u : 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::CConfigReader_ResetMappingStruct(self, nullptr, p); });
    }
}
