// Differential test: FUN_0040c930 (0x0040C930) against the original code. thiscall, no stack arguments; writes the vtable pointer; EAX is never written (the caller's EAX comes back):
// the original is entered through lab::EaxThunk with a random EAX and the same value is passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040c930.cpp"

LAB_TEST(0x0040C930, 7, FUN_0040c930) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040C930);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040c930(self, k); });
    }
}
