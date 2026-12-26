// Differential test: FUN_005ec3f0 (0x005EC3F0) against the original code (`xor al,al ; ret 4`: ECX unread, one stack argument popped by the callee). Only AL is written: EAX = entry EAX & 0xFFFFFF00,
// so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. The original is called __stdcall with one argument, which the
// `ret 4` pops (an arity error would unbalance the stack of the host).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ec3f0.cpp"

LAB_TEST(0x005EC3F0, 5, FUN_005ec3f0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    lab::EaxThunk th(0x005EC3F0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t k = c.rng.u32(), a1 = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1); }, [&] { return h2::impl::FUN_005ec3f0(nullptr, k, a1); });
    }
}
