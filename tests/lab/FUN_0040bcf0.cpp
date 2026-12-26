// Differential test: FUN_0040bcf0 (0x0040BCF0, thiscall, no stack argument, plain RET: this+4 = 0 (dword), this+8 = 0 (byte), EAX = this) against the original code.
// No call, no global. The object block is random (sometimes already zero at the cleared fields) and compared afterwards; EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0040bcf0.cpp"

LAB_TEST(0x0040BCF0, 11, FUN_0040bcf0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040BCF0;
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        if (i % 7 == 0) { blk[0x0C] = 0; blk[0x0D] = 0; blk[0x0E] = 0; blk[0x0F] = 0; blk[0x10] = 0; }
        void* self = blk + 8 + (i % 2) * 2;   // element starts 8 or 10 bytes into the block (array stride 0x0A)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040bcf0(self, nullptr); });
    }
}
