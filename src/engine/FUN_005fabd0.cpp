// FUN_005fabd0 -- 0x005FABD0 -- enginedatabase.cpp: reads up to a2 bytes from the current block of a block-buffered stream: the block index this+0x22 selects a slot (data present
// this[0x12 + 4*idx], flags this[0x1A + 4*idx] bit 0 = "last block"); the block data lives at this[0x43] + this[0x3B] * idx + this[0x53] (read offset +0x53, block size +0x3B, last-block size +0x4B).
//
//   uint32_t __thiscall FUN_005fabd0(void* this, void* dst, int32_t want, uint32_t* got, uint32_t* where);   // RET 0x10; EAX = 3 (stream finished), 0 (no block), 1 or 2 (2 = the last block ended)
//
//   if (this[0x26]) { *got = 0; return 3; }
//   idx = this[0x22];  if (this[0x12 + 4*idx] == 0) { *got = 0; if (where) *where = this[0x3B]*idx + this[0x53] + this[0x43]; return 0; }
//   last = this[0x1A + 4*idx] & 1;  avail = (last ? this[0x4B] : this[0x3B]) - this[0x53];  ret = 1;  done = false;
//   if (avail > want) *got = want;                                                 // signed compare
//   else { if (last && this[0x47] == 0) this[0x26] = 1;  *got = avail;  done = true;  if (this[0x1A + 4*idx] & 1) ret = 2; }
//   if (dst && *got) copy *got bytes from this[0x3B]*idx + this[0x43] + this[0x53] to dst (`rep movsd` + `rep movsb`: forward, dwords then bytes);
//   if (where) *where = this[0x3B]*idx + this[0x43] + this[0x53];
//   this[0x53] += *got;
//   if (done) { this[0x1A + 4*this[0x22]] = 0; this[0x53] = 0; this[0x12 + 4*this[0x22]] = 0; this->slot2(1); n = this[0x22] + 1; this[0x22] = n; if (n == this[0x2B]) this[0x22] = 0; }
//   return ret;
//
// Slot 2 = [vtable+8] of this, one stack arg (the epilogue pops the saved registers right after the call, so it pops its argument); its result is not used. The index fields are re-read after
// the stores exactly as the original does. receiver: this (slot 2, own vtable not stored here). Plain C++. Verified in the function lab (tests/lab/FUN_005fabd0.cpp).
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fabd0(void* self, void* /*edx*/, void* dst, int32_t want, uint32_t* got, uint32_t* where) {
    uint8_t* const t = (uint8_t*)self;
    if (h2::rd<uint8_t>(t, 0x26) != 0) {
        *got = 0;
        return 3u;
    }
    const uint32_t idx = h2::rd<uint32_t>(t, 0x22);
    if (h2::rd<uint32_t>(t, 0x12 + 4 * idx) == 0) {
        *got = 0;
        if (where != nullptr) *where = h2::rd<uint32_t>(t, 0x3B) * idx + h2::rd<uint32_t>(t, 0x53) + h2::rd<uint32_t>(t, 0x43);
        return 0u;
    }
    const uint32_t last = h2::rd<uint32_t>(t, 0x1A + 4 * idx) & 1u;
    const uint32_t off = h2::rd<uint32_t>(t, 0x53);
    uint32_t ret = 1;
    bool done = false;
    const int32_t avail = (int32_t)((last ? h2::rd<uint32_t>(t, 0x4B) : h2::rd<uint32_t>(t, 0x3B)) - off);
    if (avail > want) {
        *got = (uint32_t)want;
    } else {
        if (last && h2::rd<uint8_t>(t, 0x47) == 0) h2::wr<uint8_t>(t, 0x26, 1);
        *got = (uint32_t)avail;
        done = true;
        if (h2::rd<uint8_t>(t, 0x1A + 4 * idx) & 1) ret = 2;
    }
    if (dst != nullptr) {
        const uint32_t n = *got;
        if (n != 0) {
            const uint8_t* src = (const uint8_t*)(uintptr_t)(h2::rd<uint32_t>(t, 0x3B) * idx + h2::rd<uint32_t>(t, 0x43) + h2::rd<uint32_t>(t, 0x53));
            uint8_t* d = (uint8_t*)dst;
            for (uint32_t k = 0; k < (n >> 2); ++k) { uint32_t v; memcpy(&v, src, 4); memcpy(d, &v, 4); src += 4; d += 4; }
            for (uint32_t k = 0; k < (n & 3); ++k) *d++ = *src++;
        }
    }
    if (where != nullptr) *where = h2::rd<uint32_t>(t, 0x3B) * idx + h2::rd<uint32_t>(t, 0x43) + h2::rd<uint32_t>(t, 0x53);
    h2::wr<uint32_t>(t, 0x53, h2::rd<uint32_t>(t, 0x53) + *got);
    if (done) {
        h2::wr<uint32_t>(t, 0x1A + 4 * h2::rd<uint32_t>(t, 0x22), 0u);
        h2::wr<uint32_t>(t, 0x53, 0u);
        h2::wr<uint32_t>(t, 0x12 + 4 * h2::rd<uint32_t>(t, 0x22), 0u);
        h2::vcall<uint32_t>(self, 2, 1u);   // [vtable+8]
        const uint32_t n = h2::rd<uint32_t>(t, 0x22) + 1;
        h2::wr<uint32_t>(t, 0x22, n);
        if (n == h2::rd<uint32_t>(t, 0x2B)) h2::wr<uint32_t>(t, 0x22, 0u);
    }
    return ret;
}

} // namespace h2::impl
