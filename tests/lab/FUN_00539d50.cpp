// Differential test: FUN_00539d50 (0x00539D50, plain RET) against the original code. Direct callees mocked: 0x00539C10 (__thiscall, no stack argument; MockZ: 0 or a random non-zero
// value, which is the function's own result) and 0x00424330 (GeomRefToPtr, __thiscall, 1 stack argument; returns a pointer to a mock object whose vtable slot 115 (+0x1CC, 1 stack argument,
// AL result with random junk above) is mocked). Global fixture: 0x006A8C64 (g_pSysInterface, via sysif.h; its +0x98 is only passed on). Paths: lookup 0, derived-from false, true.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00539d50.cpp"

LAB_TEST(0x00539D50, 56, FUN_00539d50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00539D50;
    lab::CallMocks cm;
    cm.mock(0x00539C10, (void*)&lab::MockZ<0x00539C10>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x00539D51, 0x00539D68});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00539d50(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
