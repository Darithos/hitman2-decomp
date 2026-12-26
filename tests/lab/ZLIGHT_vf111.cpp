// Differential test: ZLIGHT_vf111 (0x00442CE0) against the original code. Lab v2: the direct call 0x0043C870 (1 stack arg, RET 4) is mocked.
// Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf; the engine object's flag byte (+0xB99) is driven to zero and non-zero explicitly.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLIGHT_vf111.cpp"

LAB_TEST(0x00442CE0, 51, ZLIGHT_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00442CE0;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, uint32_t>::fn);
    cm.sites({0x00442CF0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t other[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        sys.fill(c.rng);
        sys.engine[0xB99] = c.rng.coin() ? 0 : static_cast<uint8_t>(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZLIGHT_vf111(self, nullptr, other); });
    }
}
