// Differential test: FUN_00614cd0 (0x00614CD0) against the original code (__thiscall, one stack argument, RET 4): [this + 0x3F + index*4] = 0, EAX = index. The table lives in the
// mock block; the index is kept inside it (and a negative index is driven too: the block starts 0x80 bytes into a larger arena so index -4 stays inside).
#include "lab.h"
#include "../../src/engine/FUN_00614cd0.cpp"

LAB_TEST(0x00614CD0, 15, FUN_00614cd0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00614CD0;
    alignas(16) uint8_t arena[0x300];
    uint8_t* const self = arena + 0x80;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const uint32_t idx = (c.rng.below(8) == 0) ? (uint32_t)(-(int32_t)(1 + c.rng.below(8))) : c.rng.below(0x60);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_00614cd0(self, nullptr, idx); });
    }
}
