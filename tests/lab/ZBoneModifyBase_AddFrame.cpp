// Differential test: ZBoneModifyBase_AddFrame (0x006133E0) against the original code (__thiscall, five stack arguments, RET 0x14). The count at this+0x5D is driven through 0..7 (4 = the full
// table: nothing is written and EAX is the caller's EAX, so the original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`); the record base this+0x0D+20*n
// and the five stores (argument order a0->+4, a1->+0, a2->+8, a3->+0xC, a4->+0x10) are compared through the post-state of the whole object. Full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZBoneModifyBase_AddFrame.cpp"

LAB_TEST(0x006133E0, 56, ZBoneModifyBase_AddFrame) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x006133E0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t n = (c.rng.below(3) == 0) ? 4u : c.rng.below(8);
        lab::put32(self, 0x5D, n);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2, a3, a4); }, [&] { return h2::impl::ZBoneModifyBase_AddFrame(self, k, a0, a1, a2, a3, a4); });
    }
}
