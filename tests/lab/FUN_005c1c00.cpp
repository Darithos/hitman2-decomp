// Differential test: FUN_005c1c00 (0x005C1C00, pool iterator "push back") against the original code. __thiscall, one stack argument (RET 4); EAX = the unsigned quotient (arg - base) / stride in full,
// [+0x10] decremented, the low 16 bits of the quotient stored at table[pos-1]. The stride is never 0 (the original traps with #DE, so does ours; not driven). The table sits inside a larger block with room
// before it so pos == 0 (index 0xFFFFFFFF, address table-2) is driven too.
#include "lab.h"
#include "../../src/engine/FUN_005c1c00.cpp"

LAB_TEST(0x005C1C00, 32, FUN_005c1c00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C1C00;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t block[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(block, sizeof block);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, block, sizeof block);
        lab::putp(self, 0x04, block + 0x10);
        lab::put32(self, 0x10, c.rng.below(0x40));
        uint32_t stride = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: stride = 1; break;
            case 1: stride = 0xFFFFFFFFu; break;
            case 2: stride = 4 + 4 * c.rng.below(32); break;
            default: break;
        }
        if (stride == 0) stride = 3;
        lab::put32(self, 0x0C, stride);
        uint32_t arg = c.rng.u32();
        if (c.rng.below(3) == 0) arg = lab::get32(self, 0) + stride * c.rng.below(0x10000);     // an exact multiple: remainder 0, quotient fits 16 bits
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005c1c00(self, nullptr, arg); });
    }
}
