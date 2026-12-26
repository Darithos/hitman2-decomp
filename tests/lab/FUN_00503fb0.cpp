// Differential test: FUN_00503fb0 (0x00503FB0) against the original code. __thiscall, one stack argument (RET 4), no branch and no call: stores the argument at this+0xF5
// (unaligned dword) and returns it in EAX (compared in full).
#include "lab.h"
#include "../../src/engine/FUN_00503fb0.cpp"

LAB_TEST(0x00503FB0, 13, FUN_00503fb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00503FB0;
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = (i & 3) == 0 ? lab::specialF32(c.rng) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_00503fb0(self, nullptr, v); });
    }
}
