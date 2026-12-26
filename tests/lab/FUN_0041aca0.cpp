// Differential test: FUN_0041aca0 (0x0041ACA0) against the original code (a __stdcall function, RET 4, no ECX). A block of 0x80 bytes, p = block + 0x40 so that the header words
//   [p-8] .. [p-0x20] are all inside it. Driven: [p-8] non-negative (early return, EAX = that word), negative with a non-zero XOR (stores it at [p-0x10]), negative with XOR == 0
//   (stores 1). The post-state (the stored check word) and the full EAX are compared.
#include "lab.h"
#include "../../src/engine/FUN_0041aca0.cpp"

LAB_TEST(0x0041ACA0, 39, FUN_0041aca0) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x0041ACA0;
    alignas(16) uint8_t blk[0x80];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    uint8_t* const p = blk + 0x40;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        const uint32_t kind = c.rng.below(4);
        if (kind == 0) lab::put32(p, (size_t)-8 + 0, c.rng.u32() & 0x7FFFFFFFu);                     // non-negative: early return
        else if (kind == 1) lab::put32(p, (size_t)-8 + 0, c.rng.u32() | 0x80000000u);                 // negative, random rest (XOR non-zero almost always)
        else {                                                                                       // negative, XOR of the six words == 0 -> 1
            const uint32_t w8 = c.rng.u32() | 0x80000000u;
            const uint32_t wc = c.rng.u32(), w14 = c.rng.u32(), w18 = c.rng.u32(), w1c = c.rng.u32();
            lab::put32(p, (size_t)-8, w8);
            lab::put32(p, (size_t)-0xC, wc);
            lab::put32(p, (size_t)-0x14, w14);
            lab::put32(p, (size_t)-0x18, w18);
            lab::put32(p, (size_t)-0x1C, w1c);
            lab::put32(p, (size_t)-0x20, (kind == 2) ? (w8 ^ wc ^ w14 ^ w18 ^ w1c) : (w8 ^ wc ^ w14 ^ w18 ^ w1c ^ 0x00010000u));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_0041aca0(nullptr, nullptr, p); });
    }
}
