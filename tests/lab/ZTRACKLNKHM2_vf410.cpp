// Differential test: ZTRACKLNKHM2_vf410 (0x0050AAC0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf: +0x98 = the engine object, only passed to the mocked 0x00424330).
// 0x00424330 (GeomRefToPtr) is mocked: it returns one of two mock objects or 0. The objects' vf115 is a plain mock whose AL is 0 / non-zero (upper EAX bits random): the function only
// tests AL, and returns the object or 0 as a full EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf410.cpp"

namespace {
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32(), k = lab::ret32();
    return (r & 0xFFFFFF00u) | ((k % 3 == 0) ? 0u : (1u + (k >> 8) % 255u));          // AL = 0 about a third of the time, else any non-zero byte; junk above
}
} // namespace

LAB_TEST(0x0050AAC0, 58, ZTRACKLNKHM2_vf410) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050AAC0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);               // __thiscall, 1 stack arg; result = a mock object or null
    cm.sites({0x0050AAD2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    lab::g_retPtrs = {objA, objB, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZTRACKLNKHM2_vf410(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
