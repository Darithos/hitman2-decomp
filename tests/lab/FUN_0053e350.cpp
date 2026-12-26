// Differential test: FUN_0053e350 (0x0053E350, `mov al,[esp+4] ; test al,al ; setz al ; mov [ecx+0x123],al ; ret 4`) against the original code. Only AL is written, so the
// original is entered through lab::EaxThunk with a random EAX K and the reimplementation gets the same K as `entryEax`; the full EAX is compared. The argument's low byte is driven
// to 0 and non-zero, with random junk in its upper bytes (only the low byte may matter). The byte at this+0x123 is compared through the Scene.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0053e350.cpp"

LAB_TEST(0x0053E350, 18, FUN_0053e350) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0053E350);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        uint32_t a = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: a &= 0xFFFFFF00u; break;            // low byte 0, junk above: the setz path
            case 1: a = (a & 0xFFFFFF00u) | (1u + c.rng.below(255)); break;   // low byte non-zero
            default: break;                             // random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0053e350(self, k, a); });
    }
}
