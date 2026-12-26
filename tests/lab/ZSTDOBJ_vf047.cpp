// Differential test: ZSTDOBJ_vf047 (0x004551A0) against the original code; the helper at 0x0043D270 runs as original code in both versions.
#include "lab.h"
#include "../../src/engine/ZSTDOBJ_vf047.cpp"

LAB_TEST(0x004551A0, 30, ZSTDOBJ_vf047) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);           // EAX = the reloaded flag word (bit 0 cleared when bits 1..3 are clear)
    const Fn original = (Fn)0x004551A0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x14, (c.rng.below(2) == 0) ? c.rng.below(32) : c.rng.u32());       // small flag words hit every combination of bits 0..3
        const uint32_t a = (c.rng.u32() & 0xFFFFFF00u) | ((c.rng.below(2) == 0) ? 0u : (1u + c.rng.below(255)));   // only the low byte matters
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZSTDOBJ_vf047(self, nullptr, a); });
    }
}
