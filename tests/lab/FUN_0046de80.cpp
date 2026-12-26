// Differential test: FUN_0046de80 (0x0046DE80, __thiscall, one stack argument, RET 4) against the original code. `this+0x5A` points at a 16-byte-element array; the result is 1 when
// elem.+0xC == 0 or (signed) elem.+4 < [g_pSysInterface+0x38] - 0x5000, else 0. g_pSysInterface (0x006A8C64) is a pointer global to a block; elem.+4 is driven to the limit -1, the limit,
// +1 and across the signed wrap. EAX (full 32 bits, 0 or 1) is compared; nothing is written.
#include "lab.h"
#include "../../src/engine/FUN_0046de80.cpp"

LAB_TEST(0x0046DE80, 54, FUN_0046de80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046DE80;
    alignas(16) uint8_t self[0x100], arr[0x140], sys[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, sys, sizeof sys);
        lab::put32(self, 0x5A, (uint32_t)(uintptr_t)arr);
        const uint32_t index = c.rng.below(8);
        uint8_t* e = arr + (index << 4);
        if (c.rng.below(4) == 0) lab::put32(e, 0xC, 0);                  // null +0xC: returns 1 without touching the global
        else if (c.rng.below(2) == 0) lab::put32(e, 0xC, c.rng.u32() | 1u);
        const uint32_t now = (c.rng.below(3) == 0) ? c.rng.u32() : (0x5000u + c.rng.below(0x100000u));
        lab::put32(sys, 0x38, now);
        const uint32_t limit = now - 0x5000u;
        switch (c.rng.below(8)) {
            case 0: lab::put32(e, 4, limit - 1); break;
            case 1: lab::put32(e, 4, limit); break;
            case 2: lab::put32(e, 4, limit + 1); break;
            case 3: lab::put32(e, 4, 0x80000000u); break;
            case 4: lab::put32(e, 4, 0x7FFFFFFFu); break;
            default: break;                                              // random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::FUN_0046de80(self, nullptr, index); });
    }
}
