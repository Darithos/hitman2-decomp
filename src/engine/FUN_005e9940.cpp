// FUN_005e9940 -- 0x005E9940 -- vm_image_info.cpp: update(data, len) of a 64-byte-block hash (MD5 style): this+0x10 / this+0x14 = the 64-bit bit counter (low / high dword), this+0x18 = the 64-byte block buffer.
//
//   uint32_t __thiscall FUN_005e9940(void* this, uint32_t a1 /*data*/, uint32_t a2 /*len*/);   // ECX = this (`mov ebx,ecx`), RET 8; the result is not meaningful (see EAX below)
//
//   lo = [this+0x10]; fill = (lo >> 3) & 0x3F;   [this+0x10] = lo + len*8;   if ([this+0x10] < len*8) ++[this+0x14];   [this+0x14] += len >> 29;
//   space = 64 - fill;
//   if (len >= space) {                                          // `cmp ecx,ebp ; jc short`
//       copy space bytes data -> buffer+fill;  0x005E9A70(ECX = this; buffer)  (RET 4)      // the block is now full
//       for (s = space + 0x3F, e = space; s < len; s += 0x40, e += 0x40) 0x005E9A70(ECX = this; data + s - 0x3F)       // whole blocks straight from the data
//       fill = 0;  done = e (= space + 64k) ;
//   } else done = 0;
//   copy (len - done) bytes data+done -> buffer+fill;           // the tail (`rep movsd` + `rep movsb`)
//
// EAX at the RET: the byte count of the last copy (len - done), written by `mov eax,ecx` before the final `rep movsd` on every path; callers cannot rely on it but the lab compares it in full.
// The copies are forward `rep movsd` + `rep movsb` between disjoint blocks (the game's buffer and the caller's data), std::memcpy gives the same bytes.
// Verified in the function lab (tests/lab/FUN_005e9940.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e9940(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint8_t* const buf = static_cast<uint8_t*>(self) + 0x18;
    const uint8_t* const data = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(a1));
    const uint32_t lo = h2::rd<uint32_t>(self, 0x10);
    uint32_t fill = (lo >> 3) & 0x3Fu;
    const uint32_t bits = a2 << 3;
    const uint32_t newLo = lo + bits;
    h2::wr<uint32_t>(self, 0x10, newLo);
    if (newLo < bits) h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(self, 0x14) + 1);
    h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(self, 0x14) + (a2 >> 29));
    const uint32_t space = 0x40u - fill;
    uint32_t done = 0;
    if (a2 >= space) {
        std::memcpy(buf + fill, data, space);
        h2::callThis<uint32_t>(0x005E9A70, self, (uint32_t)(uintptr_t)buf);
        uint32_t s = space + 0x3Fu;
        done = space;
        while (s < a2) {
            h2::callThis<uint32_t>(0x005E9A70, self, (uint32_t)(uintptr_t)(data + s - 0x3Fu));
            s += 0x40u;
            done += 0x40u;
        }
        fill = 0;
    }
    const uint32_t rest = a2 - done;
    std::memcpy(buf + fill, data + done, rest);
    return rest;
}

} // namespace h2::impl
