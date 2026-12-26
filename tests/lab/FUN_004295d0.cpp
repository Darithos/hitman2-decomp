// Differential test: FUN_004295d0 (0x004295D0) against the original code (__thiscall, one stack argument p, RET 4). p == 0 returns at once (EAX = 0); otherwise the
// counter at the unaligned +0x59 is decremented and (int)(p - [this+0x51]) >> 5 is stored as a WORD at [this+0x55] + 2*counter and returned in EAX (full EAX compared).
// The word array is a separate block; [this+0x55] points at its middle, the counter is driven over -15..16 so the store lands at index -16..15 (inside the block);
// p is 0 a quarter of the time, otherwise random, so p - base covers both signs (SAR vs SHR) and both blocks are compared afterwards.
// Size 35 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x004295F0 (3 bytes), 0x004295F3.. is nop padding.
#include "lab.h"
#include "../../src/engine/FUN_004295d0.cpp"

LAB_TEST(0x004295D0, 35, FUN_004295d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004295D0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t arr[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::put32(self, 0x55, (uint32_t)(uintptr_t)(arr + 0x20));
        lab::put32(self, 0x59, (uint32_t)((int32_t)c.rng.below(32) - 15));
        const uint32_t p = (c.rng.below(4) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_004295d0(self, nullptr, p); });
    }
}
