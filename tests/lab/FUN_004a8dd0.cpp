// Differential test: FUN_004a8dd0 (0x004A8DD0, __thiscall, one argument, RET 4) against the original code. The eleven stream helpers 0x0042BDA0 (word, 2 calls), 0x0042BE20 (byte, 2 calls) and
// 0x0042BDE0 (dword, 7 calls) are __thiscall with ECX = stream, one stack argument, RET 4 (read in their asm), each writes all of EAX: mocked (log ECX and the destination pointer, random result).
// The flag dword at this+8 is random (bit 6 must be cleared, the rest kept); EAX = (last helper result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004a8dd0.cpp"

LAB_TEST(0x004A8DD0, 160, FUN_004a8dd0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A8DD0;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, void*>::fn);
    cm.sites({0x004A8DE7, 0x004A8DF2, 0x004A8DFD, 0x004A8E08, 0x004A8E13, 0x004A8E1E, 0x004A8E2C, 0x004A8E3A, 0x004A8E48, 0x004A8E56, 0x004A8E64});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004a8dd0(self, nullptr, stream); });
    }
}
