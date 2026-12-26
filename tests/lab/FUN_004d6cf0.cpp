// Differential test: FUN_004d6cf0 (0x004D6CF0, `mov [ecx+0x72],-1 ; ret`) against the original code. __thiscall, no stack argument, plain RET. The function never writes EAX: the original is
// entered through lab::EaxThunk with a chosen K, the same K is passed as `entryEax`, and the full EAX is compared. The object (odd offset 0x72) is the post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004d6cf0.cpp"

LAB_TEST(0x004D6CF0, 8, FUN_004d6cf0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004D6CF0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d6cf0(self, k); });
    }
}
