// Differential test: FUN_005fa1c0 (0x005FA1C0, __thiscall, no stack argument, plain RET) against the original code. Slot 12 (call [vt+0x30]) is mocked (no stack argument, result unused).
// this = 0x8030-byte block: id lists at +0x14 and +0x4014, counts at +0x8014 / +0x8018, write pointer at +0x8021 (unaligned) -> an output block. Counts: <= 0 and 1..6.
#include "lab.h"
#include "../../src/engine/FUN_005fa1c0.cpp"

LAB_TEST(0x005FA1C0, 164, FUN_005fa1c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA1C0;
    lab::MockVT vt;
    vt.set(12, (void*)&lab::MockU32<12>::fn);
    static uint8_t self[0x8040];
    alignas(16) uint8_t outBlk[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outBlk, sizeof outBlk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, 0x80);
        lab::fill(c.rng, self + 0x4000, 0x60);
        lab::fill(c.rng, self + 0x8000, 0x40);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        lab::putp(self, 0, vt.slot);
        auto pick = [&]() -> int32_t { const uint32_t s = c.rng.below(8); return s == 0 ? 0 : s == 1 ? -1 - (int32_t)c.rng.below(3) : 1 + (int32_t)c.rng.below(6); };
        lab::put32(self, 0x8014, (uint32_t)pick());
        lab::put32(self, 0x8018, (uint32_t)pick());
        lab::putp(self, 0x8021, outBlk + 4 * c.rng.below(4));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa1c0(self, nullptr); });
    }
}
