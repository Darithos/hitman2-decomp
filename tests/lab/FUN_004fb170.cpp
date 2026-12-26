// Differential test: FUN_004fb170 (0x004FB170) against the original code. __thiscall, one stack argument, RET 4. The argument is made equal to the (unaligned) dword at this+0x271
// about half of the time and differs by one bit otherwise; the full EAX (0 or 2) is compared.
#include "lab.h"
#include "../../src/engine/FUN_004fb170.cpp"

LAB_TEST(0x004FB170, 26, FUN_004fb170) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004FB170;
    alignas(16) uint8_t self[0x280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t v;
        std::memcpy(&v, self + 0x271, 4);
        uint32_t id;
        switch (c.rng.below(4)) {
            case 0: id = v; break;
            case 1: id = v ^ (1u << c.rng.below(32)); break;
            case 2: id = 0; break;
            default: id = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return h2::impl::FUN_004fb170(self, nullptr, id); });
    }
}
