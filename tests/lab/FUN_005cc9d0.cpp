// Differential test: FUN_005cc9d0 (0x005CC9D0) against the original code. __thiscall, one stack argument (a tree node), RET 4; no calls, no globals. The tree lives in one arena of 16-byte nodes
// (+0 parent, +4 first child, +8 second child; the sentinel `nil` is its own node whose address is stored at this+8). Parents always have a smaller index than their children (the climbing loop terminates);
// children are attached to a random free slot of the parent, so leaves, left-only, right-only and deep chains all occur. EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005cc9d0.cpp"

LAB_TEST(0x005CC9D0, 66, FUN_005cc9d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CC9D0;
    constexpr int N = 40;
    alignas(16) uint8_t arena[16 * (N + 1)];
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    uint8_t* const nil = arena + 16 * N;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        lab::putp(self, 8, nil);
        for (int k = 0; k < N; ++k) { lab::putp(arena, 16 * k + 4, nil); lab::putp(arena, 16 * k + 8, nil); }
        lab::putp(arena, 0, nil);
        const int depthBias = (int)c.rng.below(3);
        for (int k = 1; k < N; ++k) {
            const int p = depthBias == 0 ? (int)c.rng.below((uint32_t)k) : (depthBias == 1 ? k - 1 - (int)c.rng.below(k < 3 ? (uint32_t)k : 3u) : (int)c.rng.below((uint32_t)k));
            lab::putp(arena, 16 * k, arena + 16 * p);
            const uint32_t slot = 4 + 4 * c.rng.below(2);
            if (lab::get32(arena, 16 * p + slot) == (uint32_t)(uintptr_t)nil) lab::putp(arena, 16 * p + slot, arena + 16 * k);
            else {
                const uint32_t other = slot == 4 ? 8 : 4;
                if (lab::get32(arena, 16 * p + other) == (uint32_t)(uintptr_t)nil) lab::putp(arena, 16 * p + other, arena + 16 * k);
            }
        }
        void* const node = arena + 16 * c.rng.below(N);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_005cc9d0(self, nullptr, node); });
    }
}
