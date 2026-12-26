// Differential test: ZHM2MovementBaseMove_GetActiveWalkDefsList (0x00529C30, __thiscall, no stack argument, plain RET) against the original code. [this+4] is the owner object (MockVT,
// slot 319 = `call [vtable+0x4FC]`, no argument, MockZ: AL zero about half of the time), [this+0x44C] is a second block whose bytes +0xB61 / +0xB69 are driven (0x20 bit, 1 bit, 2 bit set / clear);
// the owner's dword +0x440 has bits 0x400 / 0x800 driven. EAX (a pointer into the object) is compared in full; the mock records the call so a missing call fails the call log.
#include "lab.h"
#include "../../src/engine/ZHM2MovementBaseMove_GetActiveWalkDefsList.cpp"

LAB_TEST(0x00529C30, 112, ZHM2MovementBaseMove_GetActiveWalkDefsList) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00529C30;
    lab::MockVT vt;
    vt.set(319, (void*)&lab::MockZ<319>::fn);
    alignas(16) uint8_t self[0x500], owner[0x500], player[0xC00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(player, sizeof player);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, player, sizeof player);
        lab::putp(self, 4, owner);
        lab::putp(self, 0x44C, player);
        lab::putp(owner, 0, vt.slot);
        if (c.rng.below(2) == 0) player[0xB61] &= ~0x20u;
        if (c.rng.below(2) == 0) player[0xB69] &= ~0x01u;
        if (c.rng.below(2) == 0) player[0xB69] &= ~0x02u;
        uint32_t f = c.rng.u32();
        if (c.rng.below(2) == 0) f &= ~0x400u;
        if (c.rng.below(2) == 0) f &= ~0x800u;
        lab::put32(owner, 0x440, f);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementBaseMove_GetActiveWalkDefsList(self, nullptr); });
    }
}
