// Differential test: FUN_00417010 (0x00417010) against the original code (__thiscall, one stack argument i, RET 4). The flag byte at this+0x808+5*i is read; bit 7 is
// returned in AL (EAX bits 8..31 = those of i), and bit 7 is cleared when bit 1 is set. Full EAX compared; the whole object block is compared afterwards.
// i is driven over -64..299 (negative indices give EAX bits 8..31 = 0xFFFFFF and a record below +0x808); the flag byte is random with bits 1 and 7 forced to every combination.
// Size 34 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x0041702F (3 bytes), 0x00417032.. is nop padding.
#include "lab.h"
#include "../../src/engine/FUN_00417010.cpp"

LAB_TEST(0x00417010, 34, FUN_00417010) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00417010;
    alignas(16) static uint8_t self[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t i = (uint32_t)((int32_t)c.rng.below(364) - 64);
        uint8_t& b = self[0x808u + i * 5u];
        const uint32_t sel = c.rng.below(4);
        b = (uint8_t)((b & ~0x82u) | ((sel & 1u) ? 0x02u : 0u) | ((sel & 2u) ? 0x80u : 0u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, i); }, [&] { return h2::impl::FUN_00417010(self, nullptr, i); });
    }
}
