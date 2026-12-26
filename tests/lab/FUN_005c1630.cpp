// Differential test: FUN_005c1630 (0x005C1630, __thiscall, no stack argument, plain RET) against the original. The object is a 4-byte cursor block; the cursor points into a 128-byte
// stream whose first byte (tag) is driven over every jump-table case (tag & 0x3F = 0..14 and random ones, with random upper bits 0x40/0x80), the [p+1] == 4 marker of tag 7 is driven,
// and a 0 byte is placed at a random offset so the `repne scasb` string length varies (0..60). The returned value pointer, the advanced cursor and the stream are compared.
#include "lab.h"
#include "../../src/engine/FUN_005c1630.cpp"

LAB_TEST(0x005C1630, 134, FUN_005c1630) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C1630;
    alignas(16) uint8_t self[16];
    alignas(16) uint8_t buf[128];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        const uint32_t off = c.rng.below(8);
        lab::putp(self, 0, buf + off);
        uint32_t tag = (c.rng.below(5) == 0) ? c.rng.below(64) : c.rng.below(14);
        buf[off] = (uint8_t)(tag | (c.rng.below(4) << 6));
        if (c.rng.below(3) == 0) lab::put32(buf, off + 1, 4);
        // keep the strings terminated: a 0 byte somewhere after the tag
        buf[off + 1 + c.rng.below(60)] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c1630(self, nullptr); });
    }
}
