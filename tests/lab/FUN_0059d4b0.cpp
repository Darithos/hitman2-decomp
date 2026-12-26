// Differential test: FUN_0059d4b0 (0x0059D4B0) against the original code. __thiscall without stack arguments, plain RET; EAX = the counter of the second loop (the full 32 bits are compared).
// The two record arrays are mock blocks pointed to from the object; the counts (words) are 0 about a quarter of the time, otherwise 1..9 (also 1 exactly).
#include "lab.h"
#include "../../src/engine/FUN_0059d4b0.cpp"

LAB_TEST(0x0059D4B0, 67, FUN_0059d4b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0059D4B0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t arrA[12 * 10 + 8];
    alignas(16) uint8_t arrB[24 * 10 + 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        lab::putp(self, 0x59, arrA);
        lab::putp(self, 0x53, arrB);
        const uint16_t n1 = (c.rng.u32() & 3) == 0 ? 0 : static_cast<uint16_t>(1 + c.rng.below(9));
        const uint16_t n2 = (c.rng.u32() & 3) == 0 ? 0 : static_cast<uint16_t>(1 + c.rng.below(9));
        std::memcpy(self + 0x57, &n1, 2);
        std::memcpy(self + 0x51, &n2, 2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0059d4b0(self, nullptr); });
    }
}
