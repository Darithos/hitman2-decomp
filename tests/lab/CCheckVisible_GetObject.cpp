// Differential test: CCheckVisible_GetObject (0x0048E880, __thiscall, out pointer + key, RET 8) against the original code. No calls, no globals. The 200 object records (stride 8, id
// dword at this+0x7E; the table is unaligned and overlaps the first bytes of the seer table at +0x6BE) get ids from a small pool (duplicates, hits) or fully random ids; the key is
// the id of record 0, 199, a random record, a duplicated id (the FIRST match must win), or a value that is not present. The out dword lives in its own block: written exactly on a
// hit, left alone otherwise. EAX is compared in full (0 or 1).
#include "lab.h"
#include "../../src/engine/CCheckVisible_GetObject.cpp"

LAB_TEST(0x0048E880, 47, CCheckVisible_GetObject) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*, uint32_t);
    const Fn original = (Fn)0x0048E880;
    alignas(16) uint8_t self[0x6E0];
    alignas(16) uint8_t outBlk[16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outBlk, sizeof outBlk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const bool pool = (i & 1) != 0;
        for (uint32_t r = 0; r < 200; ++r) lab::put32(self, 0x7E + r * 8, pool ? c.rng.below(40) : c.rng.u32());
        lab::fill(c.rng, outBlk, sizeof outBlk);
        uint32_t key;
        switch (c.rng.below(6)) {
            case 0: key = lab::get32(self, 0x7E); break;                                         // record 0
            case 1: key = lab::get32(self, 0x7E + 199 * 8); break;                               // record 199 (last one)
            case 2: key = lab::get32(self, 0x7E + c.rng.below(200) * 8); break;                  // a random record
            case 3: { const uint32_t a = c.rng.below(200), b = c.rng.below(200); key = c.rng.u32(); lab::put32(self, 0x7E + a * 8, key); lab::put32(self, 0x7E + b * 8, key); break; }   // duplicate: first wins
            case 4: key = 1000u + c.rng.below(10); break;                                        // not present in the pool
            default: key = c.rng.u32(); break;
        }
        uint32_t* const out = reinterpret_cast<uint32_t*>(outBlk + 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, key); }, [&] { return h2::impl::CCheckVisible_GetObject(self, nullptr, out, key); });
    }
}
