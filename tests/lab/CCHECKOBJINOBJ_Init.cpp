// Differential test: CCHECKOBJINOBJ_Init (0x004C5620) against the original code. __thiscall, 2 stack arguments (unused, stream), RET 8; EAX = the last 0x005C1530 result in full.
// Mocked: 0x00424310 (thiscall, RET 4), 0x005C1430 x3 and 0x005C1530 x2 (thiscall on the stream, plain RET; distinct random results so a swapped store shows). Global: g_pSysInterface fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCHECKOBJINOBJ_Init.cpp"

LAB_TEST(0x004C5620, 96, CCHECKOBJINOBJ_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004C5620;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.sites({0x004C5638, 0x004C5646, 0x004C5650, 0x004C565D, 0x004C5667, 0x004C5672});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::CCHECKOBJINOBJ_Init(self, nullptr, a1, stream); });
    }
}
