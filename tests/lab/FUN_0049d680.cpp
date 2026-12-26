// Differential test: FUN_0049d680 (0x0049D680) against the original code. __thiscall with one stack argument (a1, RET 4). a1 == 0 stores 0 at this+0x7E (the global is not touched); otherwise
// this+0x7E = ((a1 << 10) + [g_pSysInterface+0x38]) >> 10 (arithmetic shift, 32-bit wrap-around). g_pSysInterface (0x006A8C64) is the standard SysIf fixture; the dword at +0x38 is random per
// case. a1 is driven with 0, boundary values (1, -1, 0x00200000, 0x7FFFFFFF, 0x80000000, values whose shift overflows) and random values. EAX = 0 is compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049d680.cpp"

LAB_TEST(0x0049D680, 43, FUN_0049d680) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0049D680;
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    static const uint32_t kSpecial[] = {0u, 1u, 0xFFFFFFFFu, 0x00200000u, 0x7FFFFFFFu, 0x80000000u, 0x003FFFFFu, 0x00400000u, 0xFFC00000u, 0x000003FFu};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t m = c.rng.below(4);
        const uint32_t a1 = (m == 0) ? 0u : (m == 1) ? kSpecial[c.rng.below(10)] : c.rng.u32();
        if (c.rng.below(5) == 0) lab::put32(sys.blk, 0x38, kSpecial[c.rng.below(10)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                                      [&] { return h2::impl::FUN_0049d680(self, nullptr, a1); });
    }
}
