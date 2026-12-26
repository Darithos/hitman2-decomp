// Differential test: CCutSequenceEvent_GetFrameNr (0x00494A50, __thiscall, no argument, plain RET) against the original code: EAX = the dword at this+0x72, compared in full.
#include "lab.h"
#include "../../src/engine/CCutSequenceEvent_GetFrameNr.cpp"

LAB_TEST(0x00494A50, 4, CCutSequenceEvent_GetFrameNr) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00494A50;
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCutSequenceEvent_GetFrameNr(self, nullptr); });
    }
}
