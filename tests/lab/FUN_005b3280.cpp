// Differential test: FUN_005b3280 (0x005B3280, `ret 0x14`) against the original code. The original does nothing and writes no register: EAX is the entry EAX, so it is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. The five stack arguments are random; the stack pointer is checked by the return
// itself (a wrong pop count corrupts the lab's frame).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b3280.cpp"

LAB_TEST(0x005B3280, 3, FUN_005b3280) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x005B3280);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32(), d = c.rng.u32(), e = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc, d, e); }, [&] { return h2::impl::FUN_005b3280(self, k, a, b, cc, d, e); });
    }
}
