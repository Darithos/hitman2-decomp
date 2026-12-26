// Differential test: FUN_00419200 (0x00419200, `mov byte ptr [ecx+0x1fac],1 ; ret`) against the original code. The object block covers 0x1FA0..0x1FBF around
// the flag (filled randomly, compared afterwards: a wider or misplaced store would show). The original never writes EAX: it is called through lab::EaxThunk with a
// random entry EAX, the same value is passed as `entryEax`, and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00419200.cpp"

LAB_TEST(0x00419200, 8, FUN_00419200) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00419200);
    const Fn original = th.as<Fn>();
    alignas(16) static uint8_t self[0x2000];
    lab::Scene sc;
    sc.add(self + 0x1FA0, 0x20);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self + 0x1FA0, 0x20);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00419200(self, k); });
    }
}
