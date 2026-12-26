// Differential test: FUN_00417100 (0x00417100) against the original code (__thiscall, one stack argument i, RET 4). The flag byte at this+0xD08+5*i is read; bit 5 is
// returned in AL (EAX bits 8..31 = those of i), and bit 5 is cleared when bit 2 is set. Full EAX compared; the whole object block is compared afterwards.
// i is driven over -64..299 (negative indices give EAX bits 8..31 = 0xFFFFFF); the flag byte is random with bits 2 and 5 forced to every combination.
// Size 36 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x00417121 (3 bytes), 0x00417124.. is nop padding.
#include "lab.h"
#include "../../src/engine/FUN_00417100.cpp"

LAB_TEST(0x00417100, 36, FUN_00417100) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00417100;
    alignas(16) static uint8_t self[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t i = (uint32_t)((int32_t)c.rng.below(364) - 64);
        uint8_t& b = self[0xD08u + i * 5u];
        const uint32_t sel = c.rng.below(4);
        b = (uint8_t)((b & ~0x24u) | ((sel & 1u) ? 0x04u : 0u) | ((sel & 2u) ? 0x20u : 0u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, i); }, [&] { return h2::impl::FUN_00417100(self, nullptr, i); });
    }
}
