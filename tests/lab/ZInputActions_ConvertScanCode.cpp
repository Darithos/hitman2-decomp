// Differential test: ZInputActions_ConvertScanCode (0x00408430) against the original code. Global fixtures: g_pSysInterface (0x006A8C64, lab::SysIf; byte [sys+0x63] driven to 0 / non-zero)
// and the (value, key) table at 0x00682140 declared over 32 entries; each iteration builds a table of n valid entries (non-zero keys) ended by a zero key, and picks the argument at the
// boundaries of the branches: a key, the first key +-1, below / above the first key, a negative first key (signed compare), zero. Full EAX compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZInputActions_ConvertScanCode.cpp"

LAB_TEST(0x00408430, 61, ZInputActions_ConvertScanCode) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00408430;
    alignas(16) uint8_t self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sc.global(0x00682140, 0x100);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sys.blk[0x63] = c.rng.below(4) == 0 ? (uint8_t)(c.rng.u32() | 1u) : 0;
        const uint32_t n = c.rng.below(8) == 0 ? 0u : c.rng.below(32);                 // number of valid entries; the entry n gets the zero key
        uint32_t keys[32];
        for (uint32_t e = 0; e < 32; ++e) {
            uint32_t k = c.rng.below(4) == 0 ? 0x80000000u + c.rng.below(8) : c.rng.below(0x200);
            if (k == 0) k = 1;
            keys[e] = k;
            sc.setG<uint32_t>(0x00682144 + 8 * e, e < n ? k : 0u);
        }
        uint32_t arg;
        switch (c.rng.below(7)) {
            case 0: arg = keys[c.rng.below(32)]; break;
            case 1: arg = keys[0] + 1; break;
            case 2: arg = keys[0] - 1; break;
            case 3: arg = 0; break;
            case 4: arg = 0xFFFFFFFFu; break;
            case 5: arg = keys[n < 32 ? n : 31]; break;
            default: arg = c.rng.u32(); break;
        }
        if (n == 0) sc.setG<uint32_t>(0x00682144, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZInputActions_ConvertScanCode(self, nullptr, arg); });
    }
}
