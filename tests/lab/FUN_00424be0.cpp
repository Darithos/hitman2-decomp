// Differential test: FUN_00424be0 (0x00424BE0) against the original code: __stdcall (RET 8, ECX not read), two arguments that are pointers to char pointers; compares the two strings (equality test).
// Strings are built so that they are equal, differ in the first byte, in the second, or later, with bytes above 0x7F (unsigned compare) and a terminating zero at every position.
// EAX is compared in FULL: 1 (equal), 0 (first greater), 0xFFFFFF00 (first smaller): `mov al,cl` leaves the upper bits of the sbb result.
#include "lab.h"
#include "../../src/engine/FUN_00424be0.cpp"

LAB_TEST(0x00424BE0, 87, FUN_00424be0) {
    typedef uint32_t(__stdcall * Fn)(void*, void*);
    const Fn original = (Fn)0x00424BE0;
    alignas(16) static uint8_t sa[0x40], sb[0x40];
    alignas(16) static uint8_t pa[8], pb[8];
    lab::Scene sc;
    sc.add(sa, sizeof sa);
    sc.add(sb, sizeof sb);
    sc.add(pa, sizeof pa);
    sc.add(pb, sizeof pb);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, sa, sizeof sa);
        const uint32_t len = c.rng.below(12);
        for (uint32_t k = 0; k < len; ++k) if (sa[k] == 0) sa[k] = 1 + (uint8_t)c.rng.below(255);
        sa[len] = 0;
        memcpy(sb, sa, sizeof sb);
        switch (c.rng.below(5)) {
            case 0: break;                                                                          // equal
            case 1: sb[c.rng.below(len + 1)] = (uint8_t)c.rng.u32(); break;                         // maybe differs at one position (maybe equal)
            case 2: { const uint32_t p = c.rng.below(len + 1); sb[p] = (uint8_t)(sa[p] + 1 + c.rng.below(3)); break; }   // above/below by a small step, incl. wrap through 0x00/0xFF
            case 3: { const uint32_t p = c.rng.below(len + 1); sb[p] = (uint8_t)(sa[p] - 1 - c.rng.below(3)); break; }
            default: lab::fill(c.rng, sb, sizeof sb); break;
        }
        lab::putp(pa, 0, sa);
        lab::putp(pb, 0, sb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pa, pb); }, [&] { return h2::impl::FUN_00424be0(nullptr, nullptr, pa, pb); });
    }
}
