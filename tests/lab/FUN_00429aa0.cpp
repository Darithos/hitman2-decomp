// Differential test: FUN_00429aa0 (0x00429AA0, __thiscall, out buffer + index, RET 8) against the original code. this+0x1D holds the table pointer. The table entry at idx is a head pointer
// followed by run dwords (value & ~7 = the start, bit 1 = range extension in steps of 0x70, bit 0 = last); values are small so the range loops stay short and the buffer bounded. The chain
// (up to 4 records of 4 dwords: three data dwords and the next pointer, with zero data dwords at the end of the last record to drive the trailing-zero adjustment) is built in a node pool.
// EAX = ((n - start) << 16) | start, compared in full; the output buffer and the table are compared.
#include "lab.h"
#include "../../src/engine/FUN_00429aa0.cpp"

LAB_TEST(0x00429AA0, 181, FUN_00429aa0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*, uint32_t);
    const Fn original = (Fn)0x00429AA0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint32_t table[24];
    alignas(16) uint8_t nodes[4][0x10];
    alignas(16) uint32_t outBlk[1024];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    for (auto& n : nodes) sc.add(n, sizeof n);
    sc.add(outBlk, sizeof outBlk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        const uint32_t idx = c.rng.below(4);
        for (uint32_t k = 0; k < 24; ++k) {
            const uint32_t flags = c.rng.below(8);
            const uint32_t big = c.rng.below(4) == 0 ? c.rng.below(0x800) : c.rng.below(0x40);
            table[k] = (big << 3) | flags;
            if (c.rng.below(5) == 0) table[k] &= ~1u;
        }
        // the run for `idx` starts at table[idx + 1]; force a terminating entry (bit 0) within 6 dwords
        table[idx + 1 + c.rng.below(6)] |= 1u;
        if (c.rng.below(6) == 0) table[idx + 1] = c.rng.below(8) | 1u;                  // first start value 0 (the `cmp [edi],0` path)
        const uint32_t chain = c.rng.below(5);                                          // 0 = no chain, else 1..4 records
        if (chain == 0) table[idx] = 0;
        else {
            lab::put32(&table[idx], 0, (uint32_t)(uintptr_t)nodes[0]);
            for (uint32_t k = 0; k < chain; ++k) {
                lab::putp(nodes[k], 0xC, k + 1 < chain ? (void*)nodes[k + 1] : nullptr);
                if (c.rng.below(3) == 0) lab::put32(nodes[k], 8, 0);
                if (c.rng.below(3) == 0) lab::put32(nodes[k], 4, 0);
            }
        }
        lab::putp(self, 0x1D, table);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, outBlk, idx); }, [&] { return h2::impl::FUN_00429aa0(self, nullptr, outBlk, idx); });
    }
}
