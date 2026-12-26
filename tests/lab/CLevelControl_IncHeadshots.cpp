// Differential test: CLevelControl_IncHeadshots (0x00507BB0, `inc dword ptr [ecx+0x208] ; ret`) against the original code. The original never writes EAX: it is entered through lab::EaxThunk
// with a random EAX K and the reimplementation gets the same K as `entryEax`; the full EAX is compared. The counter is driven through 0, 0xFFFFFFFF (wrap) and random values; the
// dword sits at an unaligned offset of the mock block.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/CLevelControl_IncHeadshots.cpp"

LAB_TEST(0x00507BB0, 7, CLevelControl_IncHeadshots) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00507BB0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x208, 0u); break;
            case 1: lab::put32(self, 0x208, 0xFFFFFFFFu); break;
            case 2: lab::put32(self, 0x208, 0x7FFFFFFFu); break;
            default: break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl_IncHeadshots(self, k); });
    }
}
