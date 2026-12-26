// Differential test: FUN_00429da0 (0x00429DA0, __thiscall, three stack arguments (idx, key, take flag; only its low byte is read), RET 12) against the original code.
// [this+0x1D] (odd offset) points at a dword list; the walk starts at list + 4 + idx*4. Random lists of single entries and [lo, hi] range pairs with ascending values
// (multiples of 8 plus random flag bits 0..2), the end bit set at random and always on the last dwords. The key is mostly an entry value, a value inside a range
// (also lo + 0x70, lo + 0x70 near the middle, both sides shorter / longer than 0x150), sometimes random. Range widths stay small so the 0x70-step call loop is short.
// Mocks: 0x00429FD0 (stdcall RET 4, ECX logged anyway) at 0x00429E39, 0x00429B60 (__thiscall RET 8) at 0x00429F2A.
// Return value (all of EAX), the call log and the list / this blocks are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429da0.cpp"

LAB_TEST(0x00429DA0, 451, FUN_00429da0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00429DA0;
    lab::CallMocks cm;
    cm.mock(0x00429FD0, (void*)&lab::MockU32<0x00429FD0, uint32_t>::fn);
    cm.mock(0x00429B60, (void*)&lab::MockU32<0x00429B60, uint32_t, uint32_t>::fn);
    cm.sites({0x00429E39, 0x00429F2A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint32_t list[40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x1D, (uint32_t)(uintptr_t)list);
        const uint32_t idx = c.rng.below(4);
        const unsigned endPct = 5 + c.rng.below(25);
        uint32_t val = 0x10000u + (c.rng.below(0x100) << 3);
        std::vector<unsigned> singles, ranges;
        unsigned k = 0;
        while (k < 36) {
            const uint32_t flags = c.rng.u32() & 4u;
            if (c.rng.coin() || k == 35) {
                list[k] = val | flags | (c.rng.below(100) < endPct ? 1u : 0u);
                if (k >= idx + 1) singles.push_back(k);
                ++k;
            } else {
                const uint32_t lo = val;
                const uint32_t hi = lo + (c.rng.below(0x50) << 3);
                list[k] = lo | 2u | flags | (c.rng.u32() & 1u);
                list[k + 1] = hi | (c.rng.u32() & 6u) | (c.rng.below(100) < endPct ? 1u : 0u);
                if (k >= idx + 1) ranges.push_back(k);
                val = hi;
                k += 2;
            }
            val += c.rng.below(0x40) << 3;
        }
        for (; k < 40; ++k) list[k] = 0xFFFFFFF9u;
        list[34] |= 1u;
        list[35] |= 1u;
        uint32_t key = c.rng.u32();
        const unsigned mode = c.rng.below(10);
        if (mode < 4 && !singles.empty()) {
            key = list[singles[c.rng.below((uint32_t)singles.size())]] & 0xFFFFFFF8u;
        } else if (mode < 9 && !ranges.empty()) {
            const unsigned r = ranges[c.rng.below((uint32_t)ranges.size())];
            const uint32_t lo = list[r] & 0xFFFFFFF8u, hi = list[r + 1] & 0xFFFFFFF8u;
            const unsigned sub = c.rng.below(4);
            if (sub == 0) key = lo + 0x70u;
            else if (sub == 1) key = lo + c.rng.below(hi - lo + 1);
            else if (sub == 2) key = c.rng.coin() ? lo : hi;
            else key = (lo + hi) / 2 + c.rng.below(0x10);
            if (key == lo + 0x70u && c.rng.coin()) list[r + 1] = (list[r + 1] & 7u) | (lo + 0x70u + c.rng.below(0x70)) ;
        } else if (mode == 9) {
            key = 0x10000u + c.rng.below(0x2000);
        }
        uint32_t take = c.rng.u32();
        if (c.rng.below(5) == 0) take &= 0xFFFFFF00u;
        else if ((take & 0xFF) == 0) take |= 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx, key, take); },
                  [&] { return h2::impl::FUN_00429da0(self, nullptr, idx, key, take); });
    }
}
