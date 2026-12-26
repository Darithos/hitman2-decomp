// Differential test: ZActivateBinoculars_Init (0x004AE9B0) against the original code. __thiscall(this, a1, a2), RET 8 (the two arguments are never read). The direct call 0x004206E0
// (RegisterZMsg: __thiscall, 4 stack arguments, RET 0x10) is mocked: it logs ECX (= the engine object at g_pSysInterface+0x98) and all four arguments and returns a random 32-bit EAX, so
// the word stored at this+0x72 and the FULL EAX are compared. Global fixture: g_pSysInterface (0x006A8C64) via tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZActivateBinoculars_Init.cpp"

LAB_TEST(0x004AE9B0, 44, ZActivateBinoculars_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004AE9B0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, RET 0x10
    cm.sites({0x004AE9CF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZActivateBinoculars_Init(self, nullptr, a1, a2); });
    }
}
