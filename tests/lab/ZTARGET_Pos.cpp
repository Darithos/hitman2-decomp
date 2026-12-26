// Differential test: ZTARGET_Pos (0x0046FD80, __thiscall, plain RET) against the original code. EAX = (this + 0x25) or 0 when the dword at this+0x25 is 0x7FFFFFFF (a branch-free select),
// compared in full; the cases around the marker (0x7FFFFFFE, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0) are driven explicitly. `self` is used at several byte offsets inside its block.
#include "lab.h"
#include "../../src/engine/ZTARGET_Pos.cpp"

LAB_TEST(0x0046FD80, 21, ZTARGET_Pos) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046FD80;
    alignas(16) uint8_t blk[0x80];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    static const uint32_t kMark[] = {0x7FFFFFFFu, 0x7FFFFFFEu, 0x80000000u, 0xFFFFFFFFu, 0u, 0x7FFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* const self = blk + c.rng.below(0x20);
        if (i % 3 != 0) lab::put32(self, 0x25, kMark[c.rng.below(6)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTARGET_Pos(self, nullptr); });
    }
}
