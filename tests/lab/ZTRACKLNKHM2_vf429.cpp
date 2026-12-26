// Differential test: ZTRACKLNKHM2_vf429 (0x0050CA70) against the original code. Lab v2: the direct call 0x00424330 (GeomRefToPtr) is mocked and returns a pointer to one
// of two test blocks (the original writes through it: the blocks are regions of the Scene); global fixture: 0x006A8C64 (g_pSysInterface) -> the SysIf block.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf429.cpp"

LAB_TEST(0x0050CA70, 32, ZTRACKLNKHM2_vf429) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050CA70;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);   // __thiscall, 1 stack arg, returns a pointer from lab::g_retPtrs
    cm.sites({0x0050CA84});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t r0[0x40];
    alignas(16) uint8_t r1[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(r0, sizeof r0);
    sc.add(r1, sizeof r1);
    sys.declare(sc);
    lab::g_retPtrs = {(void*)r0, (void*)r1};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, r0, sizeof r0);
        lab::fill(c.rng, r1, sizeof r1);
        sys.fill(c.rng);
        const uint32_t ref = c.rng.below(4) == 0 ? 0u : c.rng.u32();  // zero: returns at once; otherwise the call and the byte store
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZTRACKLNKHM2_vf429(self, nullptr, ref); });
    }
    lab::g_retPtrs.clear();
}
