// Differential test: ZBoid_vf206 (0x004F7C20) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, SysIf); the 0x189C field of it is zero half of the time.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf206.cpp"

LAB_TEST(0x004F7C20, 25, ZBoid_vf206) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F7C20;
    alignas(16) uint8_t self[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.coin()) lab::put32(sys.blk, 0x189C, 0u);              // the null branch: `xor eax,eax`
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBoid_vf206(self, nullptr); });
    }
}
