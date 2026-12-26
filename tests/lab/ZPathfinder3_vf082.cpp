// Differential test: ZPathfinder3_vf082 (0x00598F90) against the original code. Direct call 0x00455290 (site 0x00598F93) and the tail jump 0x00598F40 (E9 site 0x00598FA9) are mocked; the
// virtual slot 62 ([vt+0xF8], 2 stack arguments 0x10 and 0) is a vtable mock. The result of the tail target must come back unchanged in all 32 bits, the earlier results must not.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf082.cpp"

LAB_TEST(0x00598F90, 30, ZPathfinder3_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00598F90;
    lab::MockVT vt;
    vt.set(0xf8 / 4, (void*)&lab::MockU32<0xf8 / 4, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00455290, (void*)&lab::MockU32<0x00455290>::fn);
    cm.mock(0x00598F40, (void*)&lab::MockU32<0x00598F40>::fn);
    cm.sites({0x00598F93, 0x00598FA9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPathfinder3_vf082(self, nullptr); });
    }
}
