// Differential test: FUN_005ec400 (0x005EC400) against the original code (`xor al,al ; ret 8`: ECX unread, two stack arguments popped by the callee). Only AL is written: EAX = entry EAX & 0xFFFFFF00,
// so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. The original is called __stdcall with two arguments, which the
// `ret 8` pops.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ec400.cpp"

LAB_TEST(0x005EC400, 5, FUN_005ec400) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, uint32_t);
    lab::EaxThunk th(0x005EC400);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t k = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, a2); }, [&] { return h2::impl::FUN_005ec400(nullptr, k, a1, a2); });
    }
}
