// Differential test: FUN_004243c0 (0x004243C0, thiscall, no stack argument, plain RET: this+0xCC = 0; EAX never written) against the original code. The original is
// entered with a chosen EAX (lab::EaxThunk); the same value is passed as `entryEax`. The object block (0xD8 bytes) is random and compared afterwards; full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004243c0.cpp"

LAB_TEST(0x004243C0, 11, FUN_004243c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004243C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xD8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x000000FFu};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 11 == 0) h2::wr<uint32_t>(self, 0xCC, 0u);
        const uint32_t k = (i % 5 == 0) ? special[(i / 5) % 5] : c.rng.u32();   // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004243c0(self, k); });
    }
}
