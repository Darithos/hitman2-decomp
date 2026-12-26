// Differential test: ZRelayMessageList_Save (0x004A1750, __thiscall, one argument, RET 4) against the original code. Callees mocked: 0x0042BDC0 (1 site), 0x0042BD80 (2 sites) and
// 0x0042BFF0 (1 site), all __thiscall with ECX = the stream and one stack argument (RET 4); they write all of EAX, so the mocks return a random full EAX.
// The flag dword at this+8 is random (bit 6 must be cleared, the rest kept); EAX = (last result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRelayMessageList_Save.cpp"

LAB_TEST(0x004A1750, 78, ZRelayMessageList_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A1750;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, uint32_t>::fn);
    cm.sites({0x004A176B, 0x004A1779, 0x004A1787, 0x004A1792});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZRelayMessageList_Save(self, nullptr, stream); });
    }
}
