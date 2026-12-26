// Differential test: ZHM2MovementBaseMove_WantControl (0x005293B0, __thiscall, three ignored stack arguments, RET 12) against the original code. [this+4] -> block A (flags dword at +0x440), [this+0x44C] -> block B
// (byte +0xB61, dword +0xD5A). The flag dword is driven through every mask: 0x6000 bits, 0x1B bits, neither (random upper bits kept), and B's dword zero / non-zero.
// The full EAX is compared (upper bits come from the loaded dword). The unreachable mov al,1 at 0x005293DA is not covered (cov_waiver, see the source header).
#include "lab.h"
#include "../../src/engine/ZHM2MovementBaseMove_WantControl.cpp"

LAB_TEST(0x005293B0, 66, ZHM2MovementBaseMove_WantControl) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005293B0;
    alignas(16) uint8_t self[0x500];
    alignas(16) uint8_t blkA[0x500];
    alignas(16) uint8_t blkB[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blkA, sizeof blkA);
    sc.add(blkB, sizeof blkB);
    static const uint32_t bits[4] = {0, 1, 3, 4};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blkA, sizeof blkA);
        lab::fill(c.rng, blkB, sizeof blkB);
        lab::putp(self, 0x4, blkA);
        lab::putp(self, 0x44C, blkB);
        uint32_t v = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: v |= 0x2000u << c.rng.below(2); break;                       // bit 13 or 14 set
            case 1: v &= ~0x6000u; v |= 1u << bits[c.rng.below(4)]; break;      // one of the 0x1B bits set
            default: v &= ~0x601Bu; break;                                      // neither
        }
        lab::put32(blkA, 0x440, v);
        if (c.rng.below(3) == 0) lab::put32(blkB, 0xD5A, 0);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::ZHM2MovementBaseMove_WantControl(self, nullptr, a, b, d); });
    }
}
