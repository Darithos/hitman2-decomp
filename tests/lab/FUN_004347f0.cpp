// Differential test: FUN_004347f0 (0x004347F0) against the original code (__thiscall, no argument, plain RET): this -> [+0x54] -> [+0xC] -> unaligned dword at +0x23, bit 0x100000.
// Driven: null this, null this->0x54 (default flag word 0x200002), the flag bit set / clear (also with the other bits all set / all clear). Full EAX (0 or 1) compared.
#include "lab.h"
#include "../../src/engine/FUN_004347f0.cpp"

LAB_TEST(0x004347F0, 40, FUN_004347f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004347F0;
    alignas(16) uint8_t self[0x80], P[0x40], Q[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(P, sizeof P);
    sc.add(Q, sizeof Q);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, Q, sizeof Q);
        lab::putp(self, 0x54, P);
        lab::putp(P, 0x0C, Q);
        switch (c.rng.below(4)) {                                           // the flag word: bit 0x100000 forced either way, other bits random / all set / all clear
            case 0: lab::put32(Q, 0x23, lab::get32(Q, 0x23) | 0x00100000u); break;
            case 1: lab::put32(Q, 0x23, lab::get32(Q, 0x23) & ~0x00100000u); break;
            case 2: lab::put32(Q, 0x23, 0xFFFFFFFFu & ~(c.rng.below(2) ? 0x00100000u : 0u)); break;
            default: break;
        }
        void* s = self;
        const uint32_t m = c.rng.below(8);
        if (m == 0) s = nullptr;                                             // null this
        else if (m == 1) lab::put32(self, 0x54, 0);                         // null this->0x54: the default 0x200002 (bit clear) -> 1
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s); }, [&] { return h2::impl::FUN_004347f0(s, nullptr); });
    }
}
