// Differential test: ZActor_SMoveType_GetAnimHeader (0x00463560, __thiscall, no argument, plain RET) against the original code: 0 when [this] == 0, else [ [g_pSysInterface+0x98] + 0x40 ]
// + [this]. The global g_pSysInterface is the tests/lab/sysif.h fixture (the engine object at +0x98 is its second block); [this] is zero a quarter of the time. Full EAX compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZActor_SMoveType_GetAnimHeader.cpp"

LAB_TEST(0x00463560, 26, ZActor_SMoveType_GetAnimHeader) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00463560;
    alignas(16) uint8_t self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) lab::put32(self, 0, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_SMoveType_GetAnimHeader(self, nullptr); });
    }
}
