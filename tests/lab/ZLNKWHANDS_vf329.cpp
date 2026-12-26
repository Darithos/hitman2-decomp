// Differential test: ZLNKWHANDS_vf329 (0x00481810) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is only passed on to the mocked 0x00424330).
// Mocks: x (slot 203 -> one of two result objects or null), result objects (slot 193 AL-only bool with junk upper bits, slot 200 value, slot 115 AL-only bool), the holder at this+0x40F (slot 33,
// zero half of the time) and the direct call 0x00424330 (a result object or null). this+0x40F is sometimes 0 (first exit).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf329.cpp"

LAB_TEST(0x00481810, 157, ZLNKWHANDS_vf329) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                       // RET 4
    const Fn original = (Fn)0x00481810;
    alignas(16) uint8_t self[0x500];
    alignas(16) uint8_t xo[0x40], holder[0x40], resA[0x200], resB[0x200];
    lab::MockVT xvt, hvt, rvt;
    xvt.set(203, (void*)&lab::MockPtr<203>::fn);
    hvt.set(33, (void*)&lab::MockZ<33, uint32_t, uint32_t>::fn);
    rvt.set(193, (void*)&lab::MockBool<193>::fn);
    rvt.set(200, (void*)&lab::MockU32<200, uint32_t>::fn);
    rvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    lab::g_retPtrs.assign({(void*)resA, (void*)resB, (void*)nullptr, (void*)resA});
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x00481883});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(xo, sizeof xo);
    sc.add(holder, sizeof holder);
    sc.add(resA, sizeof resA);
    sc.add(resB, sizeof resB);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, xo, sizeof xo);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, resA, sizeof resA);
        lab::fill(c.rng, resB, sizeof resB);
        sys.fill(c.rng);
        lab::putp(xo, 0, xvt.slot);
        lab::putp(holder, 0, hvt.slot);
        lab::putp(resA, 0, rvt.slot);
        lab::putp(resB, 0, rvt.slot);
        lab::put32(self, 0x40F, c.rng.below(8) == 0 ? 0u : (uint32_t)(uintptr_t)holder);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, xo); }, [&] { return h2::impl::ZLNKWHANDS_vf329(self, nullptr, xo); });
    }
    lab::g_retPtrs.clear();
}
