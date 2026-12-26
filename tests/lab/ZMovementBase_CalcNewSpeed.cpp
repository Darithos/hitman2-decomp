// Differential test: ZMovementBase_CalcNewSpeed (0x004583A0, __thiscall, four stack arguments, RET 0x10) against the original code. No calls. a3 / a4 are the two output vectors (three dwords each):
// separate, equal, or overlapping at every dword shift (the zero stores make the order irrelevant to the final bytes but the overlap cases still prove both vectors are cleared in full); a1 / a2 are
// random pointers that must not be touched. EAX = a3 is compared in full.
#include "lab.h"
#include "../../src/engine/ZMovementBase_CalcNewSpeed.cpp"

LAB_TEST(0x004583A0, 29, ZMovementBase_CalcNewSpeed) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*, void*, void*);
    const Fn original = (Fn)0x004583A0;
    alignas(16) uint8_t blk[0x80];
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, self, sizeof self);
        uint8_t* a3 = blk + 4 * (c.rng.u32() % 8);
        uint8_t* a4 = blk + 0x40 + 4 * (c.rng.u32() % 8);
        const uint32_t m = c.rng.u32() % 5;
        if (m == 0) a4 = a3;
        else if (m == 1) a4 = a3 + 4 * (1 + c.rng.u32() % 2);
        else if (m == 2) a4 = a3 - (a3 > blk + 8 ? 4 * (1 + c.rng.u32() % 2) : 0);
        const void* a1 = (const void*)(uintptr_t)c.rng.u32();
        const void* a2 = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZMovementBase_CalcNewSpeed(self, nullptr, a1, a2, a3, a4); });
    }
}
