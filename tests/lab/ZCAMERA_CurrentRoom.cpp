// Differential test: ZCAMERA_CurrentRoom (0x004355C0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) points at the standard sysif block whose +0x98 holds the engine
// object (its +0xAD8 is the fallback room, random). The cached room at this+0x18 is zero about half of the time. EAX is compared in full (all of EAX is written on both paths).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_CurrentRoom.cpp"

LAB_TEST(0x004355C0, 25, ZCAMERA_CurrentRoom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004355C0;
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.coin()) lab::put32(self, 0x18, 0u);
        if (c.rng.below(8) == 0) lab::put32(sys.engine, 0xAD8, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCAMERA_CurrentRoom(self, nullptr); });
    }
}
