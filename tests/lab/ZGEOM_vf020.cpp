// Differential test: ZGEOM_vf020 (0x0043BD10) against the original code.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf020.cpp"

LAB_TEST(0x0043BD10, 96, ZGEOM_vf020) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043BD10;
    alignas(16) uint8_t obj[0x30], a[0x30], chunk[0x800];
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, a, sizeof a);
        memset(chunk, 0, sizeof chunk);
        lab::putp(obj, 0x10, a);
        lab::putp(a, 0x0C, chunk);
        if (c.rng.below(12) == 0) lab::put32(a, 0x0C, 0);
        if (c.rng.below(12) == 0) lab::put32(obj, 0x10, 0);
        const bool topBit = c.rng.below(8) != 0;
        const bool indexed = c.rng.coin();
        const uint32_t flags = (topBit ? 0x80000000u : 0u) | (indexed ? 0x40000000u : 0u) | (c.rng.u32() & 0x3FFFFFFFu);
        lab::put32(chunk, 0x04, flags);
        const int32_t count = c.rng.below(10) == 0 ? (int32_t)(c.rng.below(3) == 0 ? 0 : -(int32_t)c.rng.below(5)) : (int32_t)c.rng.below(12) + 1;
        lab::put32(chunk, 0x0C, (uint32_t)count);
        uint32_t idx = c.rng.below(8);
        lab::put32(chunk, 0x10, idx);
        uint32_t firstOff = indexed ? 0x14 + 4 * idx : 0x10;
        if (indexed && c.rng.below(30) == 0) {                              // entry address wraps to 0: (chunk + idx*4 + 0x14) mod 2^32 == 0
            idx = (0u - (uint32_t)(uintptr_t)chunk - 0x14u) / 4u;
            lab::put32(chunk, 0x10, idx);
        }
        // lay the entries out from the first entry; stride 8..40 bytes (a multiple of 4), the size word also carries two flag bits
        uint32_t keys[16] = {};
        uint32_t off = firstOff;
        const int laid = count > 0 ? (count > 12 ? 12 : count) : 0;
        for (int k = 0; k < laid && off + 40 < sizeof chunk; ++k) {
            const uint32_t stride = 8 + 4 * c.rng.below(9);
            keys[k] = c.rng.u32();
            lab::put32(chunk, off, keys[k]);
            lab::put32(chunk, off + 4, stride | (c.rng.u32() & 0xC0000000u));
            off += stride;
        }
        uint32_t key = c.rng.u32();
        if (laid > 0 && c.rng.below(4) != 0) key = keys[c.rng.below(laid)];     // usually a key that exists
        if (c.rng.below(10) == 0) key = 0;                                        // the zero tail of the table
        void* o = lab::Orig(c, [&] { return original(obj, key); });
        void* m = h2::impl::ZGEOM_vf020(obj, nullptr, key);
        c.eq32((uint32_t)(uintptr_t)o, (uint32_t)(uintptr_t)m, "return (entry address)");
    }
}
