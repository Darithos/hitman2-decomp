// Differential test: FUN_0046d270 (0x0046D270, __thiscall, one stack argument, RET 4) against the original code: this->end ([+8]) = this->start ([+4]) + size, returned in EAX.
// Random starts and sizes plus the 32-bit wrap-around (start + size crossing 0xFFFFFFFF) and zero. EAX is compared in full, the object after the call.
#include "lab.h"
#include "../../src/engine/FUN_0046d270.cpp"

LAB_TEST(0x0046D270, 13, FUN_0046d270) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046D270;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t size = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: size = 0; break;
            case 1: size = 0u - lab::get32(self, 4); break;          // end wraps to 0
            case 2: size = 1u - lab::get32(self, 4); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, size); }, [&] { return h2::impl::FUN_0046d270(self, nullptr, size); });
    }
}
