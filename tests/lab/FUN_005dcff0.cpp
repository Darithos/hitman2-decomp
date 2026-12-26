// Differential test: FUN_005dcff0 (0x005DCFF0, __thiscall, no stack argument, plain RET): pop the top 8-byte entry {value, tag} of a script-VM value stack, clear its tag byte and return its dword
// value (all of EAX). No call. The count is driven over 1..8 (the array holds 8 entries); the tag byte is random before the call and must be 0 after.
#include "lab.h"
#include "../../src/engine/FUN_005dcff0.cpp"

LAB_TEST(0x005DCFF0, 19, FUN_005dcff0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DCFF0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arr[8 * 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::putp(self, 0, arr);
        lab::put32(self, 8, 1 + c.rng.below(8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dcff0(self, nullptr); });
    }
}
