// Differential test: ZTRACKLNKHM2_vf428 (0x0050CA40) against the original code. The direct call 0x00424330 (GeomRefToPtr, __thiscall, one stack argument) is mocked
// (callmock.h): it logs (ECX = the engine object, the argument) and returns one of two mock blocks (g_retPtrs), whose dword at +0x18 the original then reads.
// Global fixture: g_pSysInterface (sysif.h) -> engine object at +0x98. Both branches are driven (a zero argument returns -1 without touching the global).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf428.cpp"

LAB_TEST(0x0050CA40, 37, ZTRACKLNKHM2_vf428) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050CA40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);    // __thiscall, one stack argument, returns a pointer
    cm.sites({0x0050CA54});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t R1[0x40];
    alignas(16) uint8_t R2[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(R1, sizeof R1);
    sc.add(R2, sizeof R2);
    sys.declare(sc);
    lab::g_retPtrs.assign({(void*)R1, (void*)R2});
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, R1, sizeof R1);
        lab::fill(c.rng, R2, sizeof R2);
        sys.fill(c.rng);
        const uint32_t a = (c.rng.below(4) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(nullptr, a); }, [&] { return h2::impl::ZTRACKLNKHM2_vf428(nullptr, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
