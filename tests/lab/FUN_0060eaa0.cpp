// Differential test: FUN_0060eaa0 (0x0060EAA0) against the original code, a TRUE REGISTER CONVENTION function: __fastcall(ECX = object, EDX = size), plain RET. Drives [this+0xC] == 0 and
// != 0 against size == 0x1C and others (0x1B, 0x1D, random); EAX = 0x34 or 0xFFFFFFFF (full), the vtable pointer store only on the second path.
#include "lab.h"
#include "../../src/engine/FUN_0060eaa0.cpp"

LAB_TEST(0x0060EAA0, 28, FUN_0060eaa0) {
    typedef uint32_t(__fastcall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0060EAA0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 3 != 0) lab::put32(self, 0xC, 0);
        uint32_t size;
        switch (c.rng.below(5)) {
            case 0: size = 0x1C; break;
            case 1: size = 0x1B; break;
            case 2: size = 0x1D; break;
            case 3: size = 0x1C | (1u << c.rng.below(32)); break;
            default: size = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, size); }, [&] { return h2::impl::FUN_0060eaa0(self, size); });
    }
}
