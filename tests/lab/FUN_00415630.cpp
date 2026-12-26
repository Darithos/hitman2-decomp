// Differential test: FUN_00415630 (0x00415630) against the original code. Register-argument white-space test: CL in ' ', '\t', '\r', '\n' -> AL = 1, else AL = 0; only AL is written,
// so bits 8..31 of EAX are the CALLER's EAX. The original is called through lab::EaxThunk with a random K (ECX keeps its random upper 24 bits); ours gets K as entryEax.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00415630.cpp"

LAB_TEST(0x00415630, 31, FUN_00415630) {
    typedef uint32_t(__fastcall * Fn)(uint32_t);
    lab::EaxThunk th(0x00415630);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    static const uint32_t chars[] = {0x20, 0x09, 0x0D, 0x0A, 0x00, 0x21, 0x1F, 0x08, 0x0B, 0x0C, 0x0E, 0x19, 0x2F, 0xA0, 0x8A, 0x89, 0xAD, 0x8D, 0xFF, 0x30};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t ch = (i & 1) ? chars[(i >> 1) % 20] : (c.rng.u32() & 0xFFu);
        const uint32_t ecx = (c.rng.u32() & 0xFFFFFF00u) | ch;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx); }, [&] { return h2::impl::FUN_00415630(ecx, k); });
    }
}
