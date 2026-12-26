// Differential test: ZMovementBaseMove_GetActiveWalkDefsList (0x00458F20, __thiscall, no stack argument, plain RET) against the original code. The actor at [this+4] has slot 319 mocked
// (MockU32, no stack argument; low byte driven to zero about half of the time via a scripted value) and the flags dword at actor+0x440 driven through bits 10 / 11 in all four combinations.
// EAX (the chosen member address) is compared in full.
#include "lab.h"
#include "../../src/engine/ZMovementBaseMove_GetActiveWalkDefsList.cpp"

LAB_TEST(0x00458F20, 67, ZMovementBaseMove_GetActiveWalkDefsList) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00458F20;
    lab::MockVT vt;
    vt.set(319, (void*)&lab::MockZ<319>::fn);
    alignas(16) uint8_t self[0x200], actor[0x460];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(actor, sizeof actor);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, actor, sizeof actor);
        lab::putp(self, 0x4, actor);
        lab::putp(actor, 0, vt.slot);
        uint32_t f = lab::get32(actor, 0x440) & ~0x0C00u;
        f |= (c.rng.u32() & 3u) << 10;
        lab::put32(actor, 0x440, f);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMovementBaseMove_GetActiveWalkDefsList(self, nullptr); });
    }
}
