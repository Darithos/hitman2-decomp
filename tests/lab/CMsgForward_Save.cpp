// Differential test: CMsgForward_Save (0x00488060, __thiscall, one argument, RET 4) against the original code. Both callees are mocked: 0x0042BDC0 (operator<<(dword): ECX = the stream,
// one stack argument = the value read from this+0x72, RET 4) and 0x0042BD80 (operator<<(word): ECX = the stream, one stack argument = the zero-extended word at this+0x76, RET 4; it writes
// all of EAX on its single path, so the mock returns a random full EAX). The flag dword at this+8 is random (bit 6 must be cleared, the rest kept);
// EAX = (second callee result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CMsgForward_Save.cpp"

LAB_TEST(0x00488060, 49, CMsgForward_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00488060;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x00488077, 0x00488085});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CMsgForward_Save(self, nullptr, stream); });
    }
}
