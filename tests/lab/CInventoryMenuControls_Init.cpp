// Differential test: CInventoryMenuControls_Init (0x00547980) against the original code. Two direct calls are mocked: 0x0054BD70 (__thiscall, 2 stack arguments, RET 8) and 0x005C1430
// (__thiscall on the stream a2, no stack argument, plain RET, full EAX). The mocks log ECX and the arguments; the post-state (this+0x9C, 0xA0, 0xA2) and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/CInventoryMenuControls_Init.cpp"

LAB_TEST(0x00547980, 51, CInventoryMenuControls_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00547980;
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, void*>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x0054798E, 0x00547995});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::CInventoryMenuControls_Init(self, nullptr, a1, stream); });
    }
}
