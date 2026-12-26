// Differential test: ZSoundAmbient_Load (0x004AA7B0, __thiscall, one argument, RET 4) against the original code. The nine stream helpers 0x0042BDA0 (word, 2 calls), 0x0042BDE0 (dword, 3 calls)
// and 0x0042BE20 (byte, 4 calls) are __thiscall with ECX = stream, one stack argument, RET 4 (read in their asm), each writes all of EAX: mocked (log ECX and the destination pointer, random result).
// The flag dword at this+8 is random (bit 6 must be cleared, the rest kept); EAX = (last helper result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundAmbient_Load.cpp"

LAB_TEST(0x004AA7B0, 150, ZSoundAmbient_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AA7B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, void*>::fn);
    cm.sites({0x004AA7CA, 0x004AA7D8, 0x004AA7E6, 0x004AA7F4, 0x004AA802, 0x004AA810, 0x004AA81E, 0x004AA82C, 0x004AA83A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSoundAmbient_Load(self, nullptr, stream); });
    }
}
