// Differential test: CStressMeter_SetModified (0x00560050) against the original code: four child pointers at this+0x86 / 0x8A / 0x7E / 0x82, a byte stored at +0x95 of each, in that
// order, each pointer read right before its store. The original is entered with a chosen EAX (lab::EaxThunk), the same value is passed as `entryEax`; the full EAX is compared.
// Everything lives in ONE 256-aligned arena (this at +0x100) so that the aliasing cases can be built: the child pointers point at other blocks of the arena, at the same block, or at
// `this` itself so that a store lands on one of the not-yet-read pointer fields (this+0x8A, 0x7E, 0x82): the next read must then see the modified pointer (the low byte replaced, so it
// stays inside the arena).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/CStressMeter_SetModified.cpp"

LAB_TEST(0x00560050, 52, CStressMeter_SetModified) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00560050);
    const Fn original = th.as<Fn>();
    alignas(256) static uint8_t arena[0x800];
    uint8_t* const self = arena + 0x100;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    const uint32_t offs[4] = {0x86, 0x8A, 0x7E, 0x82};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t ptr[4];
        for (int k = 0; k < 4; ++k) ptr[k] = (uint32_t)(uintptr_t)(arena + 0x300 + 0x100 * c.rng.below(4) + c.rng.below(0x60));   // a child block of the arena
        if (c.rng.below(4) == 0) ptr[1] = ptr[0];                                                                                  // two children are the same object
        if (c.rng.below(5) == 0) {                                                                                                  // a store that hits a later pointer field
            const uint32_t target = offs[1 + c.rng.below(3)];                                                                       // +0x8A, +0x7E or +0x82
            ptr[0] = (uint32_t)(uintptr_t)(self + target) - 0x95u;
        }
        if (c.rng.below(7) == 0) {                                                                                                  // the second store hits the third / fourth field
            const uint32_t target = offs[2 + c.rng.below(2)];
            ptr[1] = (uint32_t)(uintptr_t)(self + target) - 0x95u;
        }
        if (c.rng.below(9) == 0) ptr[2] = (uint32_t)(uintptr_t)(self + offs[3]) - 0x95u;                                            // the third store hits the fourth field
        for (int k = 0; k < 4; ++k) lab::put32(self, offs[k], ptr[k]);
        const uint32_t v = c.rng.u32();
        {   // A store that lands on a not-yet-read pointer field with a random AL can leave the arena (the original would fault there): predict it on a copy and skip such cases.
            uint8_t tmp[0x800];
            memcpy(tmp, arena, sizeof tmp);
            const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arena));
            bool bad = false;
            for (int k = 0; k < 4 && !bad; ++k) {
                uint32_t pv;
                memcpy(&pv, tmp + 0x100 + offs[k], 4);
                if (pv < base || pv - base + 0x95 >= sizeof tmp) bad = true;
                else tmp[pv - base + 0x95] = static_cast<uint8_t>(v);
            }
            if (bad) continue;
        }
        const uint32_t kk = c.rng.u32();
        th.set(kk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::CStressMeter_SetModified(self, kk, v); });
    }
}
