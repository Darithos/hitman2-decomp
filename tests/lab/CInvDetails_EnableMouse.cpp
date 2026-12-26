// Differential test: CInvDetails_EnableMouse (0x005473A0) against the original code. Global fixture: g_pSysInterface (0x006A8C64, a pointer, read twice) via lab/sysif.h; the byte at
// this+0x5A is driven to 0 (copy path) and to non-zero values (store-only path). Original entered with a chosen EAX (lab::EaxThunk) = entryEax; full EAX compared.
#include "lab.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/CInvDetails_EnableMouse.cpp"

LAB_TEST(0x005473A0, 55, CInvDetails_EnableMouse) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005473A0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(2) == 0) self[0x5A] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CInvDetails_EnableMouse(self, k, a1); });
    }
}
