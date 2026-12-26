// FUN_005b9320 -- 0x005B9320 -- iozip.cpp: initialise a memory-pool manager (a "block pool" of the iozip family) over the caller's buffer and register the first free block.
//
//   void* __thiscall FUN_005b9320(void* this, uint32_t base, uint32_t size, uint32_t cap);      // RET 0xC; EAX = this (`mov eax,ecx` first, never rewritten), a full dword
//
//   this[4] = cap; this[0x88] = 0;                         // capacity of the free-list table, number of segments
//   rest = size - cap * 8;  this[0] = base;  this[0xC] = 0;  this[8] = 0;  this[0x10] = base + cap * 8;     // the free-list table (cap records of 8 bytes) sits at the start of the buffer
//   this[0x14 + this[0x88] * 12] = base + cap * 8 + rest;  this[(this[0x88] + 2) * 12] = 0;                 // segment record 0: end address; record 2's first dword cleared
//   this[0x88] += 1;  this[0xC] += rest;
//   if (this[8] < this[4]) { rec = this[0] + this[8] * 8; ++this[8]; if (rec) { rec[0] = base + cap * 8; rec[1] = rest; } }       // append the free block (start, length) unless the table is full
//
// Memory accesses keep the original's order and re-reads (every field is read from memory again where the original reloads it). Verified in the function lab (tests/lab/FUN_005b9320.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b9320(void* self, void* /*edx*/, uint32_t base, uint32_t size, uint32_t cap) {
    h2::wr<uint32_t>(self, 4, cap);
    h2::wr<uint32_t>(self, 0x88, 0u);
    const uint32_t tab = cap * 8u;
    const uint32_t rest = size - tab;
    h2::wr<uint32_t>(self, 0, base);
    const uint32_t start = base + tab;
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 0x10, start);
    uint32_t n = h2::rd<uint32_t>(self, 0x88);
    h2::wr<uint32_t>(self, 0x14u + n * 12u, start + rest);
    n = h2::rd<uint32_t>(self, 0x88) + 2u;
    h2::wr<uint32_t>(self, n * 12u, 0u);
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x88) + 1u;
    const uint32_t tot = h2::rd<uint32_t>(self, 0xC) + rest;
    h2::wr<uint32_t>(self, 0x88, cnt);
    const uint32_t capNow = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0xC, tot);
    uint32_t used = h2::rd<uint32_t>(self, 8);
    if (used < capNow) {
        const uint32_t rec = h2::rd<uint32_t>(self, 0) + used * 8u;
        ++used;
        h2::wr<uint32_t>(self, 8, used);
        if (rec != 0u) {
            void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(rec));
            h2::wr<uint32_t>(r, 0, start);
            h2::wr<uint32_t>(r, 4, rest);
        }
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
