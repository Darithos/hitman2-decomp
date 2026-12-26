// Differential test: CMsgForwardToActors_Save (0x00488830). __thiscall, one stack argument (the stream object), RET 4. Four direct calls are mocked (0x0042BD80 x2, 0x0042BDC0 x2, __thiscall, 1 stack arg each);
// EAX = (last call result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CMsgForwardToActors_Save.cpp"

LAB_TEST(0x00488830, 69, CMsgForwardToActors_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00488830;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00488845, 0x00488853, 0x0048885E, 0x00488869});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CMsgForwardToActors_Save(self, nullptr, stream); });
    }
}
