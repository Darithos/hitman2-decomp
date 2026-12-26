// Differential test: FUN_0046fe30 (0x0046FE30, __thiscall, no argument, plain RET) against the original code: `mov eax,[ecx+0x35] ; test eax,eax ; setl al`. EAX = the dword with its low byte
// replaced by (dword < 0), compared in full (32 bits). The dword at +0x35 is unaligned; values around zero and the sign bit are driven explicitly.
#include "lab.h"
#include "../../src/engine/FUN_0046fe30.cpp"

LAB_TEST(0x0046FE30, 9, FUN_0046fe30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046FE30;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 0xFFu, 0x100u, 0x7FFFFFFFu, 0x80000000u, 0x800000FFu, 0xFFFFFFFFu, 0xFFFFFF00u, 0x7FFFFF00u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(2) == 0) lab::put32(self, 0x35, special[c.rng.below(sizeof special / sizeof special[0])]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0046fe30(self, nullptr); });
    }
}
