// Differential test: FUN_005ca010 (0x005CA010), __thiscall with one stack argument (RET 4). EAX: full 32 bits compared (partial-AL results over a defined upper part).
// The e == 0 path (flags >= 0) faults in the original (page 0): not driven (cov_waiver +0x20).
#include "lab.h"
#include "../../src/engine/FUN_005ca010.cpp"

LAB_TEST(0x005CA010, 129, FUN_005ca010) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA010;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t p[0x200];
    alignas(16) uint8_t arg[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, arg, sizeof arg);
        lab::putp(self, 4, p);
        // flags: sign bit always set (else the original reads page 0); bit 30 picks the table location
        const uint32_t n = c.rng.below(6);
        const bool b30 = c.rng.coin();
        lab::put32(p, 4, 0x80000000u | (b30 ? 0x40000000u : 0u) | (c.rng.u32() & 0x3FFFFFFFu));
        lab::put32(p, 0x10, n);
        const uint32_t eOff = b30 ? 0x14 + n * 4 : 0x10;
        lab::put32(p, eOff, c.rng.below(8));                       // bound
        const uint32_t idx = c.rng.below(8);
        lab::put32(arg, 0x44, c.rng.below(5) == 0 ? c.rng.u32() : idx);
        const uint32_t sel = c.rng.below(4);
        const uint32_t mbits = (sel == 0 ? 0u : sel == 1 ? 0x40000000u : sel == 2 ? 0x80000000u : 0xC0000000u);
        lab::put32(p, eOff + 4, mbits | (c.rng.u32() & 0x3FFFFFFFu));
        lab::put32(p, eOff + 8, 0x10 + c.rng.below(0x20) * 4);      // offset for the 'base = e + e[2]' path
        // make the final compare equal half of the time
        const uint32_t curIdx = lab::get32(arg, 0x44);
        uint32_t base = (mbits != 0) ? (uint32_t)(uintptr_t)p + eOff + lab::get32(p, eOff + 8) : (uint32_t)(uintptr_t)p + eOff + 8;
        const uint32_t off = base - (uint32_t)(uintptr_t)p + curIdx * 4;
        if (off + 4 <= sizeof p && c.rng.coin()) {
            lab::put32(self, 0xc, (uint32_t)(uintptr_t)arg - lab::get32(p, off));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ca010(self, nullptr, (uint32_t)(uintptr_t)arg); });
    }
}
