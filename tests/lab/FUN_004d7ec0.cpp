// Differential test: FUN_004d7ec0 (0x004D7EC0) against the original code. __thiscall, two stack arguments (RET 8). The low word of a1 is compared with the WORD at [this+0x72] (driven
// equal about half of the time, and "high word differs, low word equal" / "off by one" cases); when equal virtual slot 33 (stored vtable 0x00653828) is called with a2 (mock, one stack argument).
// EAX = 0 on both paths, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_004d7ec0.cpp"

LAB_TEST(0x004D7EC0, 29, FUN_004d7ec0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D7EC0;
    lab::MockVT vt;
    vt.set(33, (void*)&lab::MockU32<33, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t w = lab::get32(self, 0x72) & 0xFFFFu;
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: a1 = (a1 & 0xFFFF0000u) | w; break;                    // low word equal, high word random
            case 1: a1 = (a1 & 0xFFFF0000u) | ((w + 1) & 0xFFFFu); break; // off by one
            case 2: a1 = w; break;
            default: break;
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004d7ec0(self, nullptr, a1, a2); });
    }
}
