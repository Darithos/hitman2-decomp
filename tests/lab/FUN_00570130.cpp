// Differential test: FUN_00570130 (0x00570130, __thiscall(this, a, b), RET 8) against the original code.
// self / a: random blocks (a->0x15 is only handed over as ECX). g_pSysInterface (0x006A8C64, lab::SysIf; +0x98 = the engine block).
// Direct calls (all __thiscall, all read ECX, mocked with MockU32 which logs ECX): 0x00584A70 (site 0x0057013E, RET 8: 2 args), 0x00424310 (site 0x00570156,
// `mov ecx,[ecx+4] ; jmp 0x004283E0` whose RET 4 pops 1 arg), 0x0042BDC0 (site 0x0057015E, RET 4: 1 arg). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00570130.cpp"

namespace {
alignas(16) uint8_t k70130_self[0x40];
alignas(16) uint8_t k70130_a[0x40];
lab::SysIf k70130_sys;
} // namespace

LAB_TEST(0x00570130, 56, FUN_00570130) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00570130;
    lab::CallMocks cm;
    cm.mock(0x00584A70, (void*)&lab::MockU32<0x00584A70, uint32_t, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0057013E, 0x00570156, 0x0057015E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(k70130_self, sizeof k70130_self);
    sc.add(k70130_a, sizeof k70130_a);
    k70130_sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k70130_self, sizeof k70130_self);
        lab::fill(c.rng, k70130_a, sizeof k70130_a);
        k70130_sys.fill(c.rng);
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k70130_self, k70130_a, b); },
                  [&] { return h2::impl::FUN_00570130(k70130_self, nullptr, k70130_a, b); });
    }
}
