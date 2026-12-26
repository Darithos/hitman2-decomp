// Differential test: DBLK_Next (0x005BFA50, __thiscall, no stack args, plain RET) against the original code: opcode byte at [this+8] (all 0..63 masked values, 0xFF, and bytes with the high bits set),
// operands: a dword length at +1, fixed 8 / 4, a NUL-terminated string at +1. EAX (the switch index, op-1 on the default path, 0 on the string path) and the new cursor are compared in full.
#include "lab.h"
#include "../../src/engine/DBLK_Next.cpp"

LAB_TEST(0x005BFA50, 115, DBLK_Next) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BFA50;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t data[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        const uint32_t sel = c.rng.below(8);
        uint8_t op = sel == 0 ? 0xFFu : sel == 1 ? (uint8_t)c.rng.u32() : (uint8_t)(c.rng.below(16) | (c.rng.coin() ? 0xC0u : 0u));
        const uint32_t off = c.rng.below(0x40);
        data[off] = op;
        for (uint32_t k = 1; k < 0x40u; ++k) if (c.rng.below(5) == 0) data[off + k] = 0;       // NUL terminators for the string path
        lab::put32(data, off + 1, c.rng.below(0x60));                                           // the dword length operand: keeps the cursor inside the block
        lab::putp(self, 8, data + off);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::DBLK_Next(self, nullptr); });
    }
}
