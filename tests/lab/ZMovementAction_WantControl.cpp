// Differential test: ZMovementAction_WantControl (0x0045B0A0, __thiscall, three stack arguments, RET 0xC) against the original code. The owner object ([this+4], a pointer into a test buffer at a
// varying byte offset so the pointer's low byte varies) has a flag dword at +0x440 whose bit 0x00800000 is driven both ways (also with all other bits set / clear) and the byte [this+0x20] is
// driven to zero / one / random (a non-zero byte whose low bit is clear, e.g. 0x80, must still give AL = 1). EAX = (owner & 0xFFFFFF00) | AL is compared in full (bits 8..31 are the owner pointer's).
#include "lab.h"
#include "../../src/engine/ZMovementAction_WantControl.cpp"

LAB_TEST(0x0045B0A0, 31, ZMovementAction_WantControl) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0045B0A0;
    alignas(16) uint8_t self[0x40], owner[0x480];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 4, owner + c.rng.below(16));
        uint32_t flags = c.rng.u32();
        if (c.rng.below(4) == 0) flags = 0xFFFFFFFFu;
        if (c.rng.below(4) == 0) flags = 0u;
        switch (c.rng.below(3)) {
            case 0: flags |= 0x00800000u; break;
            case 1: flags &= ~0x00800000u; break;
            default: break;
        }
        // the flag word is read at (owner pointer) + 0x440: write it at that exact address
        const uint32_t optr = lab::get32(self, 4);
        memcpy((void*)(uintptr_t)(optr + 0x440), &flags, 4);
        switch (c.rng.below(4)) {
            case 0: self[0x20] = 0; break;
            case 1: self[0x20] = 1; break;
            default: break;
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZMovementAction_WantControl(self, nullptr, a1, a2, a3); });
    }
}
