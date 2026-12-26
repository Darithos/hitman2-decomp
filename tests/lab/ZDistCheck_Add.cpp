// Differential test: ZDistCheck::Add (0x004884C0) against the original code. The count at this+0x620 is driven to small values, to the values whose entry store lands on this+0x620
// and this+0x640 (store ORDER matters there), and to 0xFFFFFFFF / 0xFFFFFFFE / 0xFFFFFFFD (entry stored at +4 / +0 / -4: the block has 16 bytes of room before `this`).
#include "lab.h"
#include "../../src/engine/ZDistCheck_Add.cpp"

LAB_TEST(0x004884C0, 34, ZDistCheck_Add) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004884C0;
    alignas(16) uint8_t buf[0x700];
    uint8_t* const self = buf + 16;
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    static const uint32_t special[] = {0u, 1u, 0x186u, 0x187u, 0x18Eu, 0x18Fu, 0x185u, 0x190u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0xFFFFFFFDu, 0x17Fu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, buf, sizeof buf);
        const uint32_t cnt = (c.rng.below(3) == 0) ? c.rng.below(0x180u) : special[c.rng.below(sizeof special / sizeof special[0])];
        lab::put32(self, 0x620, cnt);
        const uint32_t e = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, e); }, [&] { return h2::impl::ZDistCheck_Add(self, nullptr, e); });
    }
}
