// Differential test: FUN_00614b70 (0x00614B70) against the original code. __thiscall, one stack argument (RET 4). Slot 3 (0xC) of this's vtable is mocked (one stack argument, RET 4)
// and returns one of two record blocks; the word at record+2 is zero about half of the time (then EAX = [rec+0x34], else 0).
#include "lab.h"
#include "../../src/engine/FUN_00614b70.cpp"

LAB_TEST(0x00614B70, 28, FUN_00614b70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00614B70;
    lab::MockVT vt;
    alignas(16) uint8_t self[0x20], recA[0x40], recB[0x40];
    lab::g_retPtrs = {recA, recB};
    vt.set(3, (void*)&lab::MockPtr<3, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recA, sizeof recA);
    sc.add(recB, sizeof recB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recA, sizeof recA);
        lab::fill(c.rng, recB, sizeof recB);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(2) == 0) { recA[2] = 0; recA[3] = 0; }
        if (c.rng.below(2) == 0) { recB[2] = 0; recB[3] = 0; }
        if (c.rng.below(8) == 0) { recA[2] = 0; recA[3] = 0x80; }                 // only the high byte of the word set
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00614b70(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
