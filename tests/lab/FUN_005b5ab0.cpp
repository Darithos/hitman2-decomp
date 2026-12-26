// Differential test: FUN_005b5ab0 (0x005B5AB0, RET 4, ECX unused). The dword at rec+0x42E is 1, 0, 0x101 (bits above the low byte), 0xFFFFFFFF or random; a random
// junk ECX is passed to both. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005b5ab0.cpp"

LAB_TEST(0x005B5AB0, 21, FUN_005b5ab0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B5AB0;
    alignas(16) uint8_t rec[0x440];
    lab::Scene sc;
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, rec, sizeof rec);
        static const uint32_t vals[] = {1u, 0u, 0x101u, 0xFFFFFFFFu, 2u};
        if (c.rng.below(4) != 0) lab::put32(rec, 0x42E, vals[c.rng.below(5)]);
        void* junk = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(junk, rec); }, [&] { return h2::impl::FUN_005b5ab0(junk, nullptr, rec); });
    }
}
