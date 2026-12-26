// Differential test: DBLK_Get (0x005C0070, __thiscall (double* out, int count), RET 8, x87 + jump table + the null-handler pattern). A synthetic record stream is built per case: each record is a tag byte
// (type 1..12 and the odd ones 0, 13, 0x3F, 0x41 (high bits), 0xFF) followed by a payload the cursor advance expects (8 / 4 / string / length-prefixed / none). The handler cell 0x006A8C88 (reached through
// the .rdata cell 0x006643D4) holds a mock (__fastcall, ECX = the record, no stack argument) that logs ECX; it is a declared global fixture. The INT3 path (handler null) is not driven (cov_waiver +0x3A).
// FNLAB_PC 24 / 53: fld float / fild / fstp double are exact, the SNaN quieting of fld is shared by both sides (same __asm).
#include "lab.h"
#include "../../src/engine/DBLK_Get.cpp"

namespace {
uint32_t dblk_fill_stream(lab::Rng& rng, uint8_t* s, size_t cap, int count) {
    size_t pos = 0;
    for (int r = 0; r < count; ++r) {
        const uint32_t k = rng.below(24);
        uint32_t tag;
        if (k < 14) tag = 1 + (k % 12);                        // types 1..12 (and 13, 14 once)
        else if (k == 14) tag = 0;
        else if (k == 15) tag = 13 + rng.below(40);            // above the table
        else if (k == 16) tag = 0xFF;
        else if (k == 17) tag = 0x3F;
        else tag = 1 + rng.below(12);
        if (k >= 20) tag |= 0x40 * (1 + rng.below(3));         // high bits are masked by `& 0x3F` (never 0xFF)
        if (tag == 0xFF && k != 16) tag = 0xBF;
        s[pos++] = (uint8_t)tag;
        const uint32_t t = tag == 0xFF ? 0xFF : (tag & 0x3F);
        const uint32_t e = t - 1;
        static const uint8_t idx[12] = {0, 1, 1, 2, 2, 4, 3, 1, 3, 1, 1, 3};
        uint32_t bytes = 0;
        if (e <= 0xB) {
            switch (idx[e]) {
                case 0: bytes = 8; break;
                case 1: bytes = 4; break;
                case 2: bytes = 1 + rng.below(7); break;       // string incl. NUL (written below)
                case 3: bytes = 4 + rng.below(8); break;       // length-prefixed (the length covers the dword itself)
                default: bytes = 0; break;
            }
        }
        for (uint32_t b = 0; b < bytes; ++b) s[pos + b] = (uint8_t)rng.u32();
        if (t == 2) lab::put32(s, pos, lab::specialF32(rng));  // float payload with special values (incl. signalling NaN)
        if (e <= 0xB && idx[e] == 2) {                         // string: nonzero bytes then NUL
            for (uint32_t b = 0; b + 1 < bytes; ++b) if (s[pos + b] == 0) s[pos + b] = 0x41;
            s[pos + bytes - 1] = 0;
        }
        if (e <= 0xB && idx[e] == 3) lab::put32(s, pos, bytes);   // cursor = rec + len + 1
        pos += bytes;
        if (pos + 64 > cap) break;
    }
    return 0;
}
} // namespace

LAB_TEST(0x005C0070, 187, DBLK_Get) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, int);
    const Fn original = (Fn)0x005C0070;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t stream[0x400];
    alignas(16) uint8_t out[8 * 6];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(out, sizeof out);
    sc.global(0x006A8C88, 4);
    lab::MockVT dummy;                                          // (unused: keeps the lab includes uniform)
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, out, sizeof out);
        const int count = 1 + (int)c.rng.below(4);
        dblk_fill_stream(c.rng, stream, sizeof stream, count);
        lab::putp(self, 8, stream);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&lab::MockU32<0x006A8C88>::fn);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, count); }, [&] { return h2::impl::DBLK_Get(self, nullptr, out, count); });
    }
}
