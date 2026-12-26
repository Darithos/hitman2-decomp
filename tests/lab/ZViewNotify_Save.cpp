// Differential test: ZViewNotify_Save (0x004B00B0, __thiscall, one argument, RET 4) against the original code. The stream operator<<(short) 0x0042BD80 (__thiscall, ECX = the stream, ONE
// stack argument = the zero-extended word, RET 4, returns the stream in all of EAX) is mocked (MockU32: logs ECX and the argument). Both calls use the ORIGINAL stream as receiver. The
// words at this+0x7A / +0x7C are random, often with the top bit set (zero extension, not sign extension); the flag dword at this+8 is random (bit 6 cleared, the rest kept).
// EAX = (second result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZViewNotify_Save.cpp"

LAB_TEST(0x004B00B0, 52, ZViewNotify_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B00B0;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x004B00CA, 0x004B00D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        if (c.rng.below(4) == 0) lab::put32(self, 0x7A, 0xFFFFFFFFu);
        if (c.rng.below(4) == 0) lab::put32(self, 0x7C, 0xFFFF8000u);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZViewNotify_Save(self, nullptr, stream); });
    }
}
