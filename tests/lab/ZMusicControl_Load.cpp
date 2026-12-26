// Differential test: ZMusicControl_Load (0x004AA010, __thiscall, one argument, RET 4) against the original code. Nine stream helpers 0x0042BE20 (byte, 2 calls), 0x0042BDE0 (dword, 3 calls) and
// 0x0042BDA0 (word, 4 calls) (__thiscall, ECX = stream, one stack argument, RET 4, each writes all of EAX) and 0x004A9EC0 (__thiscall on this, one stack argument, RET 4, mocked at 0x004AA0A9) are
// mocked; the virtual slot 9 of this (call [eax+0x24], plain RET: the base target 0x00422720 is `lea eax,[ecx+0x34]`) is a MockU32 in a mock vtable at this+0; its result is the argument of 0x004A9EC0.
// The flag dword at this+8 is random (bit 6 must be cleared, the rest kept); EAX = (0x004A9EC0 result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMusicControl_Load.cpp"

LAB_TEST(0x004AA010, 165, ZMusicControl_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AA010;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, void*>::fn);
    cm.mock(0x004A9EC0, (void*)&lab::MockU32<0x004A9EC0, uint32_t>::fn);
    cm.sites({0x004AA02A, 0x004AA038, 0x004AA046, 0x004AA054, 0x004AA062, 0x004AA070, 0x004AA07E, 0x004AA08C, 0x004AA09A, 0x004AA0A9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMusicControl_Load(self, nullptr, stream); });
    }
}
