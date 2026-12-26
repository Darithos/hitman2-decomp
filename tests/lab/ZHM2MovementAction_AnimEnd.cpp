// Differential test: ZHM2MovementAction_AnimEnd (0x0052B880, __thiscall, no stack argument, plain RET) against the original code. this holds an owner pointer at +0x21 (unaligned); the owner block is a
// separate mock block (dword at +0xB61, bytes at +0x1162, +0x11EE). EAX = the owner pointer. The owner is never this itself (the aliasing case cannot occur for the real objects).
#include "lab.h"
#include "../../src/engine/ZHM2MovementAction_AnimEnd.cpp"

LAB_TEST(0x0052B880, 66, ZHM2MovementAction_AnimEnd) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0052B880;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t owner[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 0x21, owner);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementAction_AnimEnd(self, nullptr); });
    }
}
