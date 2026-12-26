// Differential test: ZSoundClock_Save (0x004A6200, __thiscall, one argument, RET 4) against the original code. The stream operator<< 0x0042BDC0 (__thiscall, ECX = the stream, ONE stack
// argument, RET 4, returns the stream in all of EAX) is mocked (MockU32: it logs ECX and the argument and returns a random value that becomes the next call's ECX): the three chained calls
// must receive [this+0x1D2], [this+0x1F2], [this+0x1EE] in that order with the previous result as receiver. The flag dword at this+8 is random (bit 6 must be cleared, the rest kept, also
// with all bits set); EAX = (third result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundClock_Save.cpp"

LAB_TEST(0x004A6200, 58, ZSoundClock_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A6200;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004A6222, 0x004A6229, 0x004A6230});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSoundClock_Save(self, nullptr, stream); });
    }
}
