// Differential test: ZIKHAND_ZIKHAND (0x0047FF60, __thiscall constructor, two stack arguments (kind, arg), RET 8) against the original code. Direct callees (mocked): 0x0046F990 (thiscall RET 4 on
// this+4, site 0x0047FF6D) and 0x004206E0 (thiscall RET 0x10 on [g_pSysInterface+0x98], site 0x0047FFC7, random full EAX: only AX is stored). kind is 0x11 in a third of the cases (the other
// branch otherwise). EAX = this (compared in full); the constructed fields, including the unaligned dword at this+0x51, are in the post-state. g_pSysInterface = lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZIKHAND_ZIKHAND.cpp"

LAB_TEST(0x0047FF60, 129, ZIKHAND_ZIKHAND) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047FF60;
    lab::CallMocks cm;
    cm.mock(0x0046F990, (void*)&lab::MockU32<0x0046F990, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0047FF6D, 0x0047FFC7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t kind = (c.rng.below(3) == 0) ? 0x11u : c.rng.u32();
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, kind, arg); }, [&] { return h2::impl::ZIKHAND_ZIKHAND(self, nullptr, kind, arg); });
    }
}
