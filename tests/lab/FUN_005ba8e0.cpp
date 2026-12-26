// Differential test: FUN_005ba8e0 (0x005BA8E0) against the original (__thiscall, one stack argument, RET 4): remove-by-value from a small array with a parallel byte table.
//   Counts 0..12 (and some larger up to 40), the key placed at a random index or absent; the array elements 7+ overlap the count byte, which the original re-reads (buffer 0x500 so a clobbered count up to 255 stays inside).
#include "lab.h"
#include "../../src/engine/FUN_005ba8e0.cpp"

LAB_TEST(0x005BA8E0, 93, FUN_005ba8e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005BA8E0;
    alignas(16) uint8_t self[0x500];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t r = c.rng.u32();
        uint32_t n = (r & 3) == 0 ? (r >> 8) % 41u : (r >> 8) % 8u;
        self[0x1C] = (uint8_t)n;
        uint32_t key = 0x5000u + (c.rng.u32() % 8u);
        if (n && (c.rng.u32() % 4u) != 0) {
            uint32_t at = c.rng.u32() % n;
            h2::wr<uint32_t>(self, (at < 7 ? at : 6) * 4, key);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005ba8e0(self, nullptr, key); });
    }
}
