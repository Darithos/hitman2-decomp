// Differential test: ZLoadGame_Get_0042BA80 (0x0042BA80) against the original code. No calls. Copies n bytes (rep movsd n>>2, then rep movsb n&3) from *(P+0xC)+*(P+4) (P = *(this+0xC))
// to dst, then re-reads this+0xC (P2) and adds n to *(P2+0xC); EAX = P2. Cases: n = 0, 1..7, every residue mod 4, up to 0x100; dst in a separate buffer, dst overlapping the source in the
// same buffer (both directions, forward smear), dst covering this+0xC (the copy replaces the stream pointer by another valid block: P2 != P, so the re-read matters), dst covering the
// cursor field P+0xC, unaligned everything.
#include "lab.h"
#include "../../src/game/ZLoadGame_Get_0042BA80.cpp"

LAB_TEST(0x0042BA80, 57, ZLoadGame_Get_0042BA80) {
    typedef void*(__thiscall * Fn)(void*, void*, uint32_t);                             // RET 8
    const Fn original = (Fn)0x0042BA80;
    alignas(16) static uint8_t self[0x80];
    alignas(16) static uint8_t st[0x80];
    alignas(16) static uint8_t st2[0x80];
    alignas(16) static uint8_t data[0x600];
    alignas(16) static uint8_t dbuf[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(st, sizeof st);
    sc.add(st2, sizeof st2);
    sc.add(data, sizeof data);
    sc.add(dbuf, sizeof dbuf);
    static const int deltas[] = {1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 33, 64, 100};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, st, sizeof st);
        lab::fill(c.rng, st2, sizeof st2);
        lab::fill(c.rng, data, sizeof data);
        lab::fill(c.rng, dbuf, sizeof dbuf);
        const uint32_t r = c.rng.u32();
        uint32_t n = (r & 7) == 0 ? 0 : (r & 0x38) == 0x38 ? (c.rng.u32() % 0x100) : (c.rng.u32() % 20);
        if (n > 0x100) n = 0x100;
        const uint32_t sidx = 0x80 + (c.rng.u32() % 0x80);                              // source offset in data
        const uint32_t c0 = c.rng.u32() % 0x40;
        lab::putp(self, 0xC, st);
        lab::putp(st, 0xC, data + c0);                                                  // cursor
        lab::put32(st, 4, sidx - c0);                                                   // offset (may be 'negative': the sum wraps back into data)
        uint8_t* dst;
        switch (c.rng.u32() % 8) {
        case 0: case 1: dst = dbuf + (c.rng.u32() & 7); break;                          // separate buffer
        case 2: case 3: case 4: {                                                       // overlapping the source inside data
            int d = deltas[c.rng.u32() % (sizeof deltas / sizeof deltas[0])];
            if (c.rng.coin()) d = -d;
            dst = data + sidx + d;
            if (c.rng.u32() % 6 == 0) dst = data + sidx;                                // aliasing
            break;
        }
        case 5: {                                                                       // covers this+0xC: P2 becomes st2 (or stays st) after the copy
            if (n < 4) n = 4 + (c.rng.u32() % 8);
            const uint32_t j = c.rng.u32() % (n - 3);                                   // byte index of this+0xC inside the copy
            dst = self + 0xC - j;
            const bool whole = (0xC - (int)j >= 0) && (0xC - (int)j + (int)n <= (int)sizeof self);
            if (!whole) { dst = dbuf; break; }
            lab::putp(data + sidx + j, 0, (c.rng.u32() & 1) ? (const void*)st2 : (const void*)st);
            break;
        }
        case 6: {                                                                       // covers the cursor P+0xC (any garbage may land there; it is only added to)
            const uint32_t k = c.rng.u32() % 8;
            dst = st + 0xC - k;
            if (dst + n > st + sizeof st) dst = dbuf;
            break;
        }
        default: dst = st + (c.rng.u32() % 16); if (dst + n > st + sizeof st) dst = dbuf; break;   // inside the stream object (covers [P+4] and maybe the cursor)
        }
        lab::Both(c, sc, 1u, [&] { return original(self, dst, n); }, [&] { return h2::impl::ZLoadGame_Get_0042BA80(self, nullptr, dst, n); });
    }
}
