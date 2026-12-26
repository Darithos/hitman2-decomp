// Differential test: CInventoryMenuControls_OnClick (0x00547AE0) against the original code: `mov byte [ecx+0xa1],1 ; xor al,al ; ret 8`. The original is entered with a chosen EAX
// (lab::EaxThunk), the reimplementation gets the same value as entryEax; the full EAX and the written byte are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/items/CInventoryMenuControls_OnClick.cpp"

LAB_TEST(0x00547AE0, 12, CInventoryMenuControls_OnClick) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00547AE0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CInventoryMenuControls_OnClick(self, k, a1, a2); });
    }
}
