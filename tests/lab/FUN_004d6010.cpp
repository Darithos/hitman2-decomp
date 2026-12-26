// Differential test: FUN_004d6010 (0x004D6010) against the original code. __thiscall, RET 8, EAX = 0 always (full EAX compared). Two virtual calls through this: slot 22 (one stack argument,
// real target 0x0042C2B0 RET 4) and slot 23 (two stack arguments, real target 0x0042C3A0 RET 8); the vtable is the one stored by the constructor at 0x004D672B (0x006534F8). The words at
// +0x77 / +0x79 are made equal to the low word of the command in separate cases (first only, second only, both, none, one bit off); the byte at +0x83 is part of the compared post-state.
#include "lab.h"
#include "../../src/engine/FUN_004d6010.cpp"

LAB_TEST(0x004D6010, 57, FUN_004d6010) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D6010;
    lab::MockVT vt;
    vt.set(22, (void*)&lab::MockU32<22, uint32_t>::fn);
    vt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t cmd = c.rng.u32();
        const uint16_t w = static_cast<uint16_t>(cmd);
        const uint16_t wn = static_cast<uint16_t>(w ^ (1u << c.rng.below(16)));
        switch (c.rng.below(6)) {
            case 0: std::memcpy(self + 0x77, &w, 2); break;                                         // first word matches
            case 1: std::memcpy(self + 0x79, &w, 2); break;                                         // second word matches
            case 2: std::memcpy(self + 0x77, &w, 2); std::memcpy(self + 0x79, &w, 2); break;        // both match: the first wins
            case 3: std::memcpy(self + 0x77, &wn, 2); std::memcpy(self + 0x79, &wn, 2); break;      // one bit off: neither
            default: break;                                                                         // random: neither
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, a2); }, [&] { return h2::impl::FUN_004d6010(self, nullptr, cmd, a2); });
    }
}
