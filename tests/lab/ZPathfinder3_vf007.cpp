// Differential test: ZPathfinder3_vf007 (0x00598F70) against the original code. Direct calls 0x0043BC70 (site 0x00598F73), 0x00598F40 (0x00598F7A) and the tail jump 0x00599AB0 (E9 site
// 0x00598F82) are all mocked (they log ECX = this and return random EAX values; the result of the tail target must come back unchanged in all 32 bits, the earlier results must not).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf007.cpp"

LAB_TEST(0x00598F70, 23, ZPathfinder3_vf007) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00598F70;
    lab::CallMocks cm;
    cm.mock(0x0043BC70, (void*)&lab::MockU32<0x0043BC70>::fn);
    cm.mock(0x00598F40, (void*)&lab::MockU32<0x00598F40>::fn);
    cm.mock(0x00599AB0, (void*)&lab::MockU32<0x00599AB0>::fn);
    cm.sites({0x00598F73, 0x00598F7A, 0x00598F82});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPathfinder3_vf007(self, nullptr); });
    }
}
