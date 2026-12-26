// Differential test: CMenuWindow_OnFocusChanged (0x0054CC60) against the original code. Global fixture: g_pSysInterface (0x006A8C64, pointer) via lab/sysif.h. Direct calls mocked:
// 0x00424330 (GeomRefToPtr, __thiscall, one stack argument, full EAX) and 0x0054C9D0 (__thiscall, two stack arguments, RET 8, full EAX); they log ECX and the arguments. a2 is 0 about a
// third of the time (the early path); the full EAX is compared (0 / the 0x0054C9D0 result with AL cleared).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CMenuWindow_OnFocusChanged.cpp"

LAB_TEST(0x0054CC60, 44, CMenuWindow_OnFocusChanged) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0054CC60;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x0054C9D0, (void*)&lab::MockU32<0x0054C9D0, uint32_t, uint32_t>::fn);
    cm.sites({0x0054CC77, 0x0054CC81});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.below(3) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CMenuWindow_OnFocusChanged(self, nullptr, a1, a2); });
    }
}
