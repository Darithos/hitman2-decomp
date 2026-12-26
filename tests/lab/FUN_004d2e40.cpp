// Differential test: FUN_004d2e40 (0x004D2E40, __thiscall, RET 4). Stream writers mocked (__thiscall on the stream, one stack argument, RET 4): 0x0042BD80 (sites 4D2E55, 4D2E63, 4D2E71),
// 0x0042BDC0 (4D2E7C, 4D2E87, 4D2E95), 0x0042BF00 (4D2EA3). EAX = (last result & ~0xFF) | 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d2e40.cpp"

LAB_TEST(0x004D2E40, 111, FUN_004d2e40) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D2E40;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.sites({0x004D2E55, 0x004D2E63, 0x004D2E71, 0x004D2E7C, 0x004D2E87, 0x004D2E95, 0x004D2EA3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d2e40(self, nullptr, stream); });
    }
}
