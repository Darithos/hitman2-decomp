// Differential test: CKeyPressRelay_Init (0x004D6CD0, `mov [ecx+0x72],0 ; ret 8`) against the original code. __thiscall with two ignored stack arguments (RET 8). The function never writes EAX:
// the original is entered through lab::EaxThunk with a chosen K, the same K is passed as `entryEax`, and the full EAX is compared. The object (odd offset 0x72) is the post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/CKeyPressRelay_Init.cpp"

LAB_TEST(0x004D6CD0, 10, CKeyPressRelay_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x004D6CD0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CKeyPressRelay_Init(self, k, a1, a2); });
    }
}
