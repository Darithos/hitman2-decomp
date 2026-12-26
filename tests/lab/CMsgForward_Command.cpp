// Differential test: CMsgForward_Command (0x004880D0). __thiscall, two stack arguments, RET 8, EAX = 0. Global g_pSysInterface (pointer fixture). Direct call 0x00424330 (1 stack arg) is mocked with a
// pointer result (null / the object at this+0x6E / another pointer); slot 72 (+0x120) of the object at this+0x6E is mocked (3 stack args).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CMsgForward_Command.cpp"

LAB_TEST(0x004880D0, 82, CMsgForward_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004880D0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004880E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x100];
    alignas(16) uint8_t other[0x40];
    lab::MockVT vt;
    vt.set(72, (void*)&lab::MockU32<72, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {nullptr, obj, other, other};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, obj);
        if (c.rng.u32() % 4 != 0) self[8] &= ~1;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        const uint32_t k = c.rng.u32() % 3;
        if (k == 0) { self[0x76] = 0; self[0x77] = 0; }
        else if (k == 1) { self[0x76] = (uint8_t)a1; self[0x77] = (uint8_t)(a1 >> 8); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CMsgForward_Command(self, nullptr, a1, a2); });
    }
}
