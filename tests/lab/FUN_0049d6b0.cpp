// Differential test: FUN_0049d6b0 (0x0049D6B0) against the original code (__thiscall, no stack argument, plain RET). Global fixture: g_pSysInterface (0x006A8C64) points at a mock
// block whose dword +0x38 is shifted right by 10 (signed) and compared (signed) with this->0x7E. EAX = this->0x7E on every path. The boundary cases (v = limit - 1, limit, limit + 1,
// v = -1, 0, negative limits) are set explicitly.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049d6b0.cpp"

LAB_TEST(0x0049D6B0, 31, FUN_0049d6b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0049D6B0;
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t m = c.rng.below(6);
        if (m == 0) lab::put32(sys.blk, 0x38, c.rng.u32() & 0x00FFFFFFu);                         // small positive limit
        else if (m == 1) lab::put32(sys.blk, 0x38, c.rng.u32() | 0x80000000u);                     // negative limit (sar keeps the sign)
        const int32_t limit = static_cast<int32_t>(lab::get32(sys.blk, 0x38)) >> 10;
        switch (c.rng.below(9)) {
            case 0: lab::put32(self, 0x7E, static_cast<uint32_t>(limit)); break;
            case 1: lab::put32(self, 0x7E, static_cast<uint32_t>(limit + 1)); break;
            case 2: lab::put32(self, 0x7E, static_cast<uint32_t>(limit - 1)); break;
            case 3: lab::put32(self, 0x7E, 0xFFFFFFFFu); break;
            case 4: lab::put32(self, 0x7E, 0); break;
            case 5: lab::put32(self, 0x7E, c.rng.u32() | 0x80000000u); break;                    // negative: the global is not read
            default: break;                                                                       // random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049d6b0(self, nullptr); });
    }
}
