// Differential test: ZMusicControl_Save (0x004AA0C0, __thiscall, one argument, RET 4) against the original code. The nine stream helpers 0x0042BE00 (byte value, 2 calls), 0x0042BDC0 (dword value,
// 3 calls) and 0x0042BD80 (word value, 4 calls) are __thiscall with ECX = stream, one stack argument (the value), RET 4 (read in their asm), each writes all of EAX: mocked (log ECX and the value,
// random result). The fields are random, so a wrong width or offset changes the logged values. The flag dword at this+8 is random (bit 6 must be cleared, the rest kept);
// EAX = (last helper result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMusicControl_Save.cpp"

LAB_TEST(0x004AA0C0, 170, ZMusicControl_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AA0C0;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x004AA0DC, 0x004AA0EC, 0x004AA0FE, 0x004AA10C, 0x004AA11A, 0x004AA12B, 0x004AA13C, 0x004AA14D, 0x004AA15E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMusicControl_Save(self, nullptr, stream); });
    }
}
