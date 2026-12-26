// Differential test: FUN_005c9f10 (0x005C9F10) against the original (__thiscall, one stack argument, RET 4): key search in a packed chunk list (see the source header).
//   The buffer is built so that every walk stays inside it: flags (sign / 0x40000000 bits), count 0..6 (and negative), chunk sizes 8..28 with random high flag bits,
//   keys that hit the first / a later / no chunk.
#include "lab.h"
#include "../../src/engine/FUN_005c9f10.cpp"

LAB_TEST(0x005C9F10, 77, FUN_005c9f10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C9F10;
    alignas(16) uint8_t self[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t r = c.rng.u32();
        uint32_t flags = c.rng.u32();
        switch (r & 7) {
        case 0: flags &= 0x7FFFFFFFu; break;                    // positive: return 0
        case 1: case 2: flags |= 0x80000000u; flags &= ~0x40000000u; break;
        default: flags |= 0xC0000000u; break;
        }
        h2::wr<uint32_t>(self, 4, flags);
        uint32_t idx = (r >> 4) & 15;
        h2::wr<uint32_t>(self, 0x10, idx);
        int32_t count = (int32_t)((r >> 8) % 8) - 1;           // -1..6
        h2::wr<int32_t>(self, 0xC, count);
        uint32_t p = (flags & 0x40000000u) ? (0x14u + idx * 4u) : 0x10u;
        uint32_t target = c.rng.u32() % 8u;
        uint32_t key = 0x1000u + c.rng.u32() % 64u;
        uint32_t hitAt = 0xFFFFFFFFu;
        for (uint32_t k = 0; k < 7 && p + 32 < sizeof self; ++k) {
            uint32_t size = 8u + 4u * (c.rng.u32() % 6u);
            uint32_t kk = 0x2000u + k;
            if (k == target) { kk = key; hitAt = k; }
            h2::wr<uint32_t>(self, p, kk);
            h2::wr<uint32_t>(self, p + 4, size | (c.rng.u32() & 0xC0000000u));
            p += size;
        }
        (void)hitAt;
        if (c.rng.u32() % 5u == 0) key = 0x9999u;               // miss
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005c9f10(self, nullptr, key); });
    }
}
