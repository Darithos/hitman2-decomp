// Differential test: ZAnimSequence::Init (0x004B2170) against the original code. Both callees are mocked at their call sites: 0x004B20E0 (__thiscall, one argument = the SECOND
// stack argument of Init, RET 4) and 0x004B25C0 (__thiscall, no argument); EAX = the full random result of the second mock.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAnimSequence_Init.cpp"

LAB_TEST(0x004B2170, 24, ZAnimSequence_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B2170;
    lab::CallMocks cm;
    cm.mock(0x004B20E0, (void*)&lab::MockU32<0x004B20E0, uint32_t>::fn);
    cm.mock(0x004B25C0, (void*)&lab::MockU32<0x004B25C0>::fn);
    cm.sites({0x004B2178, 0x004B217F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZAnimSequence_Init(self, nullptr, a, b); });
    }
}
