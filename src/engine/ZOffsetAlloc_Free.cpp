// ZOffsetAlloc_Free -- 0x005B06D0 -- reftab.cpp (PS2 twin: ZOffsetAlloc::Free(uint32 lOffset, uint32 lSize)): returns the range [lOffset, lOffset + lSize) to the table of free (offset, size) records
// (8-byte records at [this+4], count at [this+8]) and coalesces it with the record that ends at lOffset and / or the record that starts at lOffset + lSize.
//
//   uint32_t __thiscall ZOffsetAlloc_Free(void* this, uint32_t lOffset, uint32_t lSize);   // RET 8
//
//   end = lOffset + lSize;   for (i = 0; i < n; ++i, ++rec):
//     if (rec.off == end)            { rec.size += lSize;  rec.off = lOffset;   then look at the following records for one that ends at lOffset: merge it into rec (rec.off -= o.size; rec.size += o.size) and drop it }
//     else if (rec.off + rec.size == lOffset) { rec.size += lSize;               then look at the following records for one that starts at end: merge it into rec (rec.size += o.size) and drop it }
//   no record touches the range: append (lOffset, lSize) at [base + n*8] and ++count.
//   "drop it" = CopyLastToCurrent, inlined: --count; o = the last record (base re-read from [this+4]).
// EAX AT THE RET (full dword, paths differ and callers could read it): the table base on the append path; otherwise the record pointer the original last held in EAX (the record that was grown when it was the last one
// examined, the record that was merged and overwritten by the last one, or the pointer one past the last record examined when the scan runs out): reproduced exactly (`rec` below).
// The original reads the table base / the count / `end` from its own argument slot (writes own arg slot: [esp+0x1C] = end; callee-pop convention, harmless). Convention: ECX = this (read first), two stack arguments,
// RET 8; callers: Free / FreeString / FreeSprites / FUN_00428850 / FUN_00428c60 / FUN_005b16e2 ... (direct, `this` in ECX). No virtual calls, no globals. No filler bytes.
// Verified in the function lab (tests/lab/ZOffsetAlloc_Free.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// CopyLastToCurrent (inlined): --count; *dst = last record (table base re-read from [this+4]).
inline void ZOA_DropInto(uint8_t* self, uint8_t* dst) {
    const uint32_t n = rd<uint32_t>(self, 8) - 1;
    wr<uint32_t>(self, 8, n);
    const uint8_t* const last = static_cast<const uint8_t*>(rdp(self, 4)) + n * 8;
    wr<uint32_t>(dst, 0, rd<uint32_t>(last, 0));
    wr<uint32_t>(dst, 4, rd<uint32_t>(last, 4));
}
} // namespace

uint32_t __fastcall ZOffsetAlloc_Free(void* self, void* /*edx*/, uint32_t lOffset, uint32_t lSize) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    const uint32_t end = lOffset + lSize;
    uint8_t* const base = static_cast<uint8_t*>(rdp(s, 4));
    const uint32_t count = rd<uint32_t>(s, 8);
    uint8_t* rec = base;
    uint32_t i = 0;
    if (count != 0u) {
        do {
            if (rd<uint32_t>(rec, 0) == end) {                         // the freed range ends where this record starts: grow it downwards
                wr<uint32_t>(rec, 4, rd<uint32_t>(rec, 4) + lSize);
                wr<uint32_t>(rec, 0, rd<uint32_t>(rec, 0) - lSize);
                uint8_t* const first = rec;
                const uint32_t n = rd<uint32_t>(s, 8);
                if (++i >= n) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
                for (;;) {
                    const uint32_t nextEnd = rd<uint32_t>(rec, 0xC) + rd<uint32_t>(rec, 8);
                    rec += 8;
                    if (nextEnd == lOffset) {                          // that record ends at lOffset: merge it into `first`
                        const uint32_t sz = rd<uint32_t>(rec, 4);
                        wr<uint32_t>(first, 0, rd<uint32_t>(first, 0) - sz);
                        wr<uint32_t>(first, 4, rd<uint32_t>(first, 4) + rd<uint32_t>(rec, 4));
                        ZOA_DropInto(s, rec);
                        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
                    }
                    if (!(++i < n)) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
                }
            }
            if (rd<uint32_t>(rec, 4) + rd<uint32_t>(rec, 0) == lOffset) {   // this record ends at lOffset: grow it upwards
                wr<uint32_t>(rec, 4, rd<uint32_t>(rec, 4) + lSize);
                uint8_t* const first = rec;
                const uint32_t n = rd<uint32_t>(s, 8);
                if (++i >= n) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
                for (;;) {
                    const uint32_t nextOff = rd<uint32_t>(rec, 8);
                    rec += 8;
                    if (nextOff == end) {                              // that record starts at `end`: merge it into `first`
                        wr<uint32_t>(first, 4, rd<uint32_t>(first, 4) + rd<uint32_t>(rec, 4));
                        ZOA_DropInto(s, rec);
                        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
                    }
                    if (!(++i < n)) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
                }
            }
            rec += 8;
        } while (++i != count);
    }
    wr<uint32_t>(s, 8, count + 1);                                   // no neighbour: append
    wr<uint32_t>(base, count * 8, lOffset);
    wr<uint32_t>(base, count * 8 + 4, lSize);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(base));
}

} // namespace h2::impl
