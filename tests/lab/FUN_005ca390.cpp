// Differential test: FUN_005ca390 (0x005CA390) against the original code (__thiscall in form, ECX unused, one stack argument, RET 4): EAX = movzx word [a+8]. The full EAX is compared (upper
// 16 bits must be zero even though the neighbouring bytes are random and ECX / EDX are garbage).
#include "lab.h"
#include "../../src/engine/FUN_005ca390.cpp"

LAB_TEST(0x005CA390, 11, FUN_005ca390) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA390;
    alignas(16) uint8_t self[0x20], arg[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ca390(self, nullptr, arg); });
    }
}
