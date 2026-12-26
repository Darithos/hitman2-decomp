// Differential test: ZActor_vf342 (0x00469A40) against the original code. Half of the cases pass arg = 0 (the early return, the global is not read).
// Global fixture: 0x006A8C64 (g_pSysInterface) -> the lab::SysIf block; its +0x98 engine object supplies the field at +0x40.
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf342.cpp"

LAB_TEST(0x00469A40, 29, ZActor_vf342) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00469A40;
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t arg = (i & 1) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZActor_vf342(self, nullptr, arg); });
    }
}
