// Differential test: FUN_005c0e40 (0x005C0E40, __thiscall, one stack argument `double* out`, RET 4) against the original. `this` holds the cursor into a stream buffer; the test
// builds a random run of records: a first record of ANY code 0..63 (random 0x40 / 0x80 bits; a non-advancing code 0, 6, 12..63 gets 0x40 cleared, else the original loops forever),
// then 0..6 records of every advancing code (1, 2, 3, 4, 5, 7, 8, 9, 10, 11) with 0x40 set, then a terminator byte with 0x40 clear. Payloads are random (doubles / floats include
// NaN, infinity and denormal patterns), strings are 0..8 non-zero bytes, the code-7 / code-9 skip distance is 4..12. The out array, the stream and the cursor are compared;
// EAX (the count) in full. No calls, no globals (the .rdata constant 0x0063B7F0 is real in the lab).
#include "lab.h"
#include "../../src/engine/FUN_005c0e40.cpp"

namespace {
const uint32_t kFun005c0e40Adv[10] = {1, 2, 3, 4, 5, 7, 8, 9, 10, 11};

uint32_t Fun005c0e40Payload(lab::Rng& r) {
    switch (r.below(6)) {
        case 0: return 0x7F800000u | (r.u32() & 0x807FFFFFu);                  // float inf / NaN (signalling or quiet)
        case 1: return 0x7FF00000u | (r.u32() & 0x800FFFFFu);                  // high dword of a double inf / NaN
        case 2: return r.u32() & 0x807FFFFFu;                                  // denormal / zero
        default: return r.u32();
    }
}

// writes one record of `code` (type byte `tb`) at buf+pos; returns the size (cursor advance).
uint32_t Fun005c0e40Record(lab::Rng& r, uint8_t* buf, uint32_t pos, uint32_t code, uint8_t tb) {
    buf[pos] = tb;
    switch (code) {
        case 1: lab::put32(buf, pos + 1, r.u32()); lab::put32(buf, pos + 5, Fun005c0e40Payload(r)); return 9;
        case 2: case 3: case 8: case 10: case 11: lab::put32(buf, pos + 1, Fun005c0e40Payload(r)); return 5;
        case 4: case 5: {
            const uint32_t n = r.below(9);
            for (uint32_t k = 0; k < n; ++k) buf[pos + 1 + k] = (uint8_t)(1 + r.below(255));
            buf[pos + 1 + n] = 0;
            return n + 2;
        }
        case 7: case 9: {
            const uint32_t d = 4 + r.below(9);
            lab::put32(buf, pos + 1, d);
            return d + 1;
        }
        default: return 0;
    }
}
} // namespace

LAB_TEST(0x005C0E40, 407, FUN_005c0e40) {
    typedef uint32_t(__thiscall * Fn)(void*, double*);
    const Fn original = (Fn)0x005C0E40;
    alignas(16) uint8_t self[0x10], buf[0x200], out[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, out, sizeof out);
        uint32_t pos = c.rng.below(8);
        lab::putp(self, 0, buf + pos);
        // first record: any code
        uint32_t code = (i % 3 == 0) ? c.rng.below(64) : kFun005c0e40Adv[c.rng.below(10)];
        uint8_t tb = (uint8_t)(code | (c.rng.u32() & 0xC0u));
        uint32_t sz = Fun005c0e40Record(c.rng, buf, pos, code, tb);
        if (sz == 0) { buf[pos] = (uint8_t)(tb & ~0x40u); }
        else {
            pos += sz;
            const uint32_t n = c.rng.below(7);
            for (uint32_t k = 0; k < n; ++k) {
                code = kFun005c0e40Adv[c.rng.below(10)];
                tb = (uint8_t)(code | 0x40u | (c.rng.u32() & 0x80u));
                pos += Fun005c0e40Record(c.rng, buf, pos, code, tb);
            }
            buf[pos] = (uint8_t)(c.rng.u32() & ~0x40u);                       // terminator
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (double*)out); },
                  [&] { return h2::impl::FUN_005c0e40(self, nullptr, (double*)out); });
    }
}
