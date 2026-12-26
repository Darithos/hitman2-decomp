// Differential test: CActionController_Save (0x00488D20, __thiscall, one argument, RET 4) against the original code. 0x004885C0 (__thiscall, ECX = this+0x76, one stack argument, RET 4;
// it writes all of EAX on its single path) is mocked: it logs ECX and the stream argument and returns a random value. The flag dword at this+8 is random (bit 6 must be cleared, the rest
// kept); EAX = (callee result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CActionController_Save.cpp"

LAB_TEST(0x00488D20, 22, CActionController_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00488D20;
    lab::CallMocks cm;
    cm.mock(0x004885C0, (void*)&lab::MockU32<0x004885C0, void*>::fn);
    cm.sites({0x00488D2C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CActionController_Save(self, nullptr, stream); });
    }
}
