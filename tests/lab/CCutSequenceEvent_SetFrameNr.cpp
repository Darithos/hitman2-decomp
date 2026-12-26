// Differential test: CCutSequenceEvent_SetFrameNr (0x00494A60, __thiscall, one argument, RET 4) against the original code: [this+0x72] = the argument, EAX = the argument (full 32 bits);
// the neighbouring bytes of the block must stay untouched (post-state compare).
#include "lab.h"
#include "../../src/engine/CCutSequenceEvent_SetFrameNr.cpp"

LAB_TEST(0x00494A60, 10, CCutSequenceEvent_SetFrameNr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00494A60;
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::CCutSequenceEvent_SetFrameNr(self, nullptr, v); });
    }
}
