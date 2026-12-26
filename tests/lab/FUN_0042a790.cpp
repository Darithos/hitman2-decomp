// Differential test: FUN_0042a790 (0x0042A790) against the original code. __thiscall, no stack argument, plain RET. [this+0] points at a record whose first byte's bit 0 decides: set -> EAX =
// record + 1, clear -> EAX = 0x006A537C (the address of a static string, not read). Full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_0042a790.cpp"

LAB_TEST(0x0042A790, 15, FUN_0042a790) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042A790;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t str[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, str, sizeof str);
        lab::putp(self, 0, str);
        switch (c.rng.below(3)) {
            case 0: str[0] |= 1u; break;
            case 1: str[0] &= ~1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042a790(self, nullptr); });
    }
}
