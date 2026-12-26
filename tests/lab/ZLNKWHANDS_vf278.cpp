// Differential test: ZLNKWHANDS_vf278 (0x00482D90) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is only passed on to the mocked 0x00424330).
// Mocks: 0x00424330 / this.vf309 (EDI) / this.vf308 (EBP) return one of {P1, P2, 0} so that the EBX == EDI, EBX == EBP, EDI == 0 and EBP != 0 branches all happen; P1/P2 are objects whose vf177 returns
// a result object whose vf187 is zero about half of the time and whose vf185 returns 2 about a third of the time; this.vf271 (2 stack args) returns a full random EAX (compared). `a` is 0, small, or random.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf278.cpp"

namespace {
alignas(16) uint8_t g_res[0x80];                                  // the object returned by P.vf177
uint32_t __fastcall M177(void* self, void*) { lab::rec(177, self); return (uint32_t)(uintptr_t)g_res; }
uint32_t __fastcall M185(void* self, void*) { lab::rec(185, self); const uint32_t r = lab::ret32(); return (r % 3u == 0u) ? 2u : r; }
}

LAB_TEST(0x00482D90, 210, ZLNKWHANDS_vf278) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                    // RET 4
    const Fn original = (Fn)0x00482D90;
    alignas(16) uint8_t self[0x40], p1[0x40], p2[0x40];
    lab::MockVT selfVt, pvt, rvt;
    selfVt.set(309, (void*)&lab::MockPtr<309>::fn);
    selfVt.set(308, (void*)&lab::MockPtr<308>::fn);
    selfVt.set(271, (void*)&lab::MockU32<271, uint32_t, uint32_t>::fn);
    pvt.set(177, (void*)&M177);
    rvt.set(187, (void*)&lab::MockZ<187>::fn);
    rvt.set(185, (void*)&M185);
    lab::g_retPtrs.assign({(void*)p1, (void*)p2, (void*)nullptr, (void*)p1, (void*)p2});
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x00482DA7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p1, sizeof p1);
    sc.add(p2, sizeof p2);
    sc.add(g_res, sizeof g_res);
    sys.declare(sc);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p1, sizeof p1);
        lab::fill(c.rng, p2, sizeof p2);
        lab::fill(c.rng, g_res, sizeof g_res);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(p1, 0, pvt.slot);
        lab::putp(p2, 0, pvt.slot);
        lab::putp(g_res, 0, rvt.slot);
        const uint32_t k = c.rng.below(4);
        const uint32_t a = k == 0 ? 0u : k == 1 ? 1u + c.rng.below(3) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZLNKWHANDS_vf278(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
