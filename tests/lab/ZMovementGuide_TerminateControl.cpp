// Differential test: ZMovementGuide_TerminateControl (0x004597C0, __thiscall, plain RET) against the original code. EAX = ([this+0x450] & 0xFFFFFF00) | ([this+0x450] == 0), compared in full:
// the dword is 0 in a third of the cases and otherwise random, a low-byte-only value (1..0xFF), or a value whose low byte is 0 but is non-zero (bits 8..31 set: `test eax,eax` is on all of EAX).
#include "lab.h"
#include "../../src/engine/ZMovementGuide_TerminateControl.cpp"

LAB_TEST(0x004597C0, 12, ZMovementGuide_TerminateControl) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004597C0;
    alignas(16) uint8_t self[0x460];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (i % 4) {
            case 0: lab::put32(self, 0x450, 0u); break;
            case 1: lab::put32(self, 0x450, 1u + c.rng.below(255)); break;
            case 2: lab::put32(self, 0x450, (1u + c.rng.below(0xFFFFFF)) << 8); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMovementGuide_TerminateControl(self, nullptr); });
    }
}
