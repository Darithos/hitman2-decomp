// Differential test: FUN_005faf20 (0x005FAF20, __thiscall, 4 stack args, RET 0x10) against the original. Table of 0x5B-byte records (flag byte at +0x58, embedded object at +0x10 whose vtable
// pointer is at the object's dword 0; slot 1 mocked, no arguments); enable byte this+0x17C and signed count this+0x17D (negative, 0, 1..4). Flag bytes 0/non-zero mixes, including "all busy"
// (falls out of the loop). EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005faf20.cpp"

LAB_TEST(0x005FAF20, 118, FUN_005faf20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005FAF20;
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockU32<1>::fn);
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::putp(self, k * 0x5B + 0x10, vt.slot);
            self[k * 0x5B + 0x58] = c.rng.below(2) ? (uint8_t)(1 + c.rng.below(255)) : 0;
        }
        self[0x17C] = c.rng.below(5) == 0 ? 0 : (uint8_t)(1 + c.rng.below(255));
        const uint32_t sel = c.rng.below(8);
        lab::put32(self, 0x17D, sel == 0 ? 0u : sel == 1 ? 0xFFFFFFFFu : sel == 2 ? 0x80000000u : 1 + c.rng.below(4));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::FUN_005faf20(self, nullptr, a1, a2, a3, a4); });
    }
}
