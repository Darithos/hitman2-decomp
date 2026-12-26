// Differential test: ZPlayer_vf258 (0x0045E2F0) against the original code. Global fixture: g_pSysInterface (sysif.h, only +0x98 = the engine object is read, as ECX of the mocked
// GeomRefToPtr). Mocked: 0x00424330 (RET 4, returns null or one of two geometry blocks whose +8 is a random "pointer"), 0x005BF250 (RET 0, null or a pointer),
// 0x005BD0E0 (RET 8: logs this+0xA39 and this+0xA5D) and this's slot 0x40C = index 259 (RET 0; returns the reference itself a third of the time, so both outcomes of the cmp are driven).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf258.cpp"

namespace {
uint32_t g_ref = 0;
uint32_t __fastcall M259(void* self, void*) {
    lab::rec(259, self);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? g_ref : lab::ret32();
}
} // namespace

LAB_TEST(0x0045E2F0, 102, ZPlayer_vf258) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // EAX = 0 (unresolved) or the result of vf259
    const Fn original = (Fn)0x0045E2F0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005BF250, (void*)&lab::MockPtr<0x005BF250>::fn);
    cm.mock(0x005BD0E0, (void*)&lab::MockU32<0x005BD0E0, void*, void*>::fn);
    cm.sites({0x0045E304, 0x0045E310, 0x0045E329});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(259, (void*)&M259);
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t geomA[0x40];
    alignas(16) uint8_t geomB[0x40];
    alignas(16) uint8_t helperA[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geomA, sizeof geomA);
    sc.add(geomB, sizeof geomB);
    sc.add(helperA, sizeof helperA);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geomA, sizeof geomA);
        lab::fill(c.rng, geomB, sizeof geomB);
        lab::fill(c.rng, helperA, sizeof helperA);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::g_retPtrs.clear();
        lab::g_retPtrs.push_back(nullptr);
        lab::g_retPtrs.push_back(geomA);
        lab::g_retPtrs.push_back(geomB);
        lab::g_retPtrs.push_back(helperA);
        g_ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, g_ref); }, [&] { return h2::impl::ZPlayer_vf258(self, nullptr, g_ref); });
    }
    lab::g_retPtrs.clear();
}
