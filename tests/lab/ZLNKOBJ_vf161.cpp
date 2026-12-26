// Differential test: ZLNKOBJ_vf161 (0x0047CD50) against the original code.
// EAX is compared in full: ((idx * 3) & 0xFFFFFF00) | bit, with the upper 24 bits left over from LEA EAX,[EAX+EAX*2] (MOV AL,DL only writes AL). To make those upper bits
// non-zero the test uses (a) record counts up to 300 (3*idx reaches 897: bits 8 and 9) and (b) idx values with extra high bits (m << 29): the record address is
// records + idx*24 in 32-bit arithmetic, and 24 * (m << 29) is a multiple of 2^32, so such an idx still addresses the same record (3*idx then has bits 29..31 set).
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf161.cpp"

LAB_TEST(0x0047CD50, 114, ZLNKOBJ_vf161) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, uint32_t);   // EAX: see the header of the reimplementation
    const Fn original = (Fn)0x0047CD50;
    alignas(16) uint8_t obj[0x40], recs[300 * 24 + 8];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(recs, sizeof recs);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, recs, sizeof recs);
        const uint32_t n = (c.rng.below(4) == 0) ? 1 + c.rng.below(300) : 1 + c.rng.below(7);
        lab::putp(obj, 0x1C, recs);
        lab::put32(obj, 0x20, n);
        const bool noneSet = c.rng.below(3) == 0;                                  // records 1.. all clear -> record 0 gets cleared too
        for (uint32_t r = 0; r < n; ++r) {
            uint32_t f = lab::get32(recs, r * 24 + 4);
            if (noneSet && r >= 1) f &= ~0x8u;
            lab::put32(recs, r * 24 + 4, f);
        }
        uint32_t k = c.rng.below(n);
        if (n > 1 && c.rng.below(3) == 0) k = n - 1 - c.rng.below(n < 4 ? n : 3);   // the last records: the largest 3*idx
        const int32_t idx = (int32_t)(k + (c.rng.coin() ? 0u : (c.rng.below(8) << 29)));
        const uint32_t bit = (lab::get32(recs, k * 24 + 4) >> 3) & 1;
        uint32_t flag;
        switch (c.rng.below(5)) {
            case 0: flag = bit; break;                                             // already in that state: nothing happens
            case 1: flag = 1 - bit; break;
            case 2: flag = 0; break;
            case 3: flag = 1 + c.rng.below(255); break;
            default: flag = c.rng.below(2); break;
        }
        const uint32_t arg = flag | (c.rng.coin() ? 0u : (c.rng.u32() & 0xFFFFFF00u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, idx, arg); }, [&] { return h2::impl::ZLNKOBJ_vf161(obj, nullptr, idx, (uint8_t)arg); });
    }
}
