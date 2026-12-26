// Differential test: FUN_00613840 (0x00613840) against the original code (__thiscall, no stack argument, plain RET): EAX = ([this+0x264] & 0xFFFFFF00) | byte [ragdoll+0x15], or 0 when the
// pointer is null. The ragdoll block is entered at a random non-zero low-byte offset so the pointer's own low byte differs from 0 (the upper 24 bits of EAX are the pointer's). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_00613840.cpp"

LAB_TEST(0x00613840, 17, FUN_00613840) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00613840;
    alignas(16) uint8_t self[0x280], rag[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rag, sizeof rag);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rag, sizeof rag);
        if (c.rng.below(4) == 0) lab::put32(self, 0x264, 0);
        else lab::putp(self, 0x264, rag + c.rng.below(0x40));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00613840(self, nullptr); });
    }
}
