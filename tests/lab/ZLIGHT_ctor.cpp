// Differential test: ZLIGHT_ctor (0x00442970) against the original code. Lab v2: the direct call 0x0043BAF0 (base constructor, 3 stack args) is mocked.
// Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf; the engine object's flag byte (+0xB99) is driven to zero and non-zero explicitly.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLIGHT_ctor.cpp"

LAB_TEST(0x00442970, 69, ZLIGHT_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00442970;
    lab::CallMocks cm;
    cm.mock(0x0043BAF0, (void*)&lab::MockU32<0x0043BAF0, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, 3 stack args, RET 12
    cm.sites({0x00442984});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sys.engine[0xB99] = c.rng.coin() ? 0 : static_cast<uint8_t>(1 + c.rng.below(255));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZLIGHT_ctor(self, nullptr, a1, a2, a3); });
    }
}
