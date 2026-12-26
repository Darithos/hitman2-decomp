// Differential test: ZSelectNotify_Load (0x004A1D40, __thiscall, one argument, RET 4) against the original code. Callees mocked: 0x0042BDE0 (operator>>(dword*), 3 sites) and 0x0042BDA0
// (operator>>(word*), 2 sites), both __thiscall with ECX = the stream and one stack argument = a field address (RET 4); they write all of EAX, so the mocks return a random full EAX.
// The flag dword at this+8 is random (bit 6 must be cleared, the rest kept); EAX = (last result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSelectNotify_Load.cpp"

LAB_TEST(0x004A1D40, 79, ZSelectNotify_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A1D40;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, void*>::fn);
    cm.sites({0x004A1D57, 0x004A1D62, 0x004A1D6D, 0x004A1D78, 0x004A1D83});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSelectNotify_Load(self, nullptr, stream); });
    }
}
