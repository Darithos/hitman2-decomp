// Differential test: ZAttachGeomToBone_Save (0x004B2A50, __thiscall, one stack argument, RET 4, global g_pSysInterface) against the original code. Mocks (callmock.h):
//   0x00424310 (site 0x004B2A6B, __thiscall on [sys+0x98], one argument): random full EAX (written to the stream as the first value)
//   0x0042BDC0 (sites 0x004B2A77 / 0x004B2A92 / 0x004B2A9D / 0x004B2AA8), 0x0042BE00 (0x004B2A87), 0x0042BD80 (0x004B2AB6 / 0x004B2AC4): __thiscall on the stream, one argument (RET 4), random full EAX
// The post-state compares this (the flag word +8 is cleared) and the call log (order and arguments of all eight calls). EAX is compared in full ((last write & ~0xFF) | 1).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZAttachGeomToBone_Save.cpp"

LAB_TEST(0x004B2A50, 128, ZAttachGeomToBone_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B2A50;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x004B2A6B, 0x004B2A77, 0x004B2A87, 0x004B2A92, 0x004B2A9D, 0x004B2AA8, 0x004B2AB6, 0x004B2AC4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZAttachGeomToBone_Save(self, nullptr, stream); });
    }
}
