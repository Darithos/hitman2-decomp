// Differential test: ZActor_vf341 (0x00469A10) against the original code. Slot 130 of the mock object is a MockZ (0 about half of the time: both branches run).
// Global fixture: 0x006A8C64 (g_pSysInterface) -> the lab::SysIf block; its +0x98 engine object supplies the field at +0x40.
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf341.cpp"

LAB_TEST(0x00469A10, 38, ZActor_vf341) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00469A10;
    lab::MockVT vt;
    vt.set(130, (void*)&lab::MockZ<130, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sys.fill(c.rng);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZActor_vf341(self, nullptr, arg); });
    }
}
