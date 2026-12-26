// Differential test: FUN_005ec3b0 (0x005EC3B0) against the original code (`return a1 ? a1->0x0C : 0`, ECX unread, RET 4). The original is called __stdcall with one argument; a1 is null about a quarter of
// the time, else a random block; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ec3b0.cpp"

LAB_TEST(0x005EC3B0, 17, FUN_005ec3b0) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x005EC3B0;
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        void* a1 = (c.rng.below(4) == 0) ? nullptr : (void*)obj;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1); }, [&] { return h2::impl::FUN_005ec3b0(nullptr, nullptr, a1); });
    }
}
