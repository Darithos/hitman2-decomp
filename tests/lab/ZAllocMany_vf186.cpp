// Differential test: ZAllocMany_vf186 (0x00422730) against the original code. Lab v2: the direct call 0x00422880 (DeleteEvent) is mocked (logs ECX = the engine object,
// the argument and `this`). Global fixture: 0x006A8C64 (g_pSysInterface) -> the lab::SysIf block. Half of the cases use this == 0: the original's entry EAX must come back,
// so the original is called through lab::EaxThunk with a random K and the reimplementation gets the same K as entryEax.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf186.cpp"

LAB_TEST(0x00422730, 30, ZAllocMany_vf186) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00422730);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00422880, (void*)&lab::MockU32<0x00422880, uint32_t, const void*>::fn);    // __thiscall, 2 stack args, full EAX result
    cm.sites({0x00422746});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const me = (i % 6 == 0) ? nullptr : static_cast<void*>(self);
        const uint32_t arg = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(me, arg); }, [&] { return h2::impl::ZAllocMany_vf186(me, k, arg); });
    }
}
