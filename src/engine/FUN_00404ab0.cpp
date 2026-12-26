// FUN_00404ab0 -- 0x00404AB0 -- configreader.cpp: resolves a packed id (high word = table category, low word = index) to the address of a 12-byte entry in one of the system interface's three entry tables.
//   t = [g_pSysInterface + 0x1708] (a table of three 0x10-byte descriptors: +0 = first id, +8 = base pointer, +0xC = count);   cat = a1 >> 16;   idx = a1 & 0xFFFF
//   cat 0 / 1 / 2: descriptor 0 / 1 / 2:  (base = [d+8], count = [d+0xC]);  return (count > 0 && idx < count) ? base + idx * 12 : 0
//   cat 0x42:      the first descriptor d (of the three) with  first <= idx  and  first + count > idx (signed compares):  return [d+8] + (idx - first) * 12;   none -> falls into the generic case below with base = count = a1 (the packed id itself)
//   other cats:    generic case with base = count = a1:  (a1 > 0 (signed) && idx < a1) ? a1 + idx * 12 : 0
//
//   uint32_t __stdcall FUN_00404ab0(uint32_t a1);   // RET 4, ECX not read (declared __fastcall(ecx, edx, a1))
//   EAX AT THE RET: the entry address or 0 (xor eax,eax before every path): all 32 bits.
//   Global: g_pSysInterface 0x006A8C64 (pointer, read once per call, then [+0x1708]). The original loops index 0 .. count - 1 comparing with idx; this version is the closed form of that loop (same result, no per-element iteration).
// Verified in the function lab (tests/lab/FUN_00404ab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00404ab0(void* /*ecx*/, void* /*edx*/, uint32_t a1) {
    const uint32_t cat = a1 >> 16;
    const uint32_t idx = a1 & 0xFFFFu;
    const void* const t = h2::rdp(h2::gp(0x006A8C64), 0x1708);
    uint32_t base, count;
    if (cat == 0) {
        base = h2::rd<uint32_t>(t, 0x08);
        count = h2::rd<uint32_t>(t, 0x0C);
    } else if (cat == 1) {
        base = h2::rd<uint32_t>(t, 0x18);
        count = h2::rd<uint32_t>(t, 0x1C);
    } else if (cat == 2) {
        base = h2::rd<uint32_t>(t, 0x28);
        count = h2::rd<uint32_t>(t, 0x2C);
    } else {
        if (cat == 0x42) {
            const uint8_t* d = static_cast<const uint8_t*>(t);
            for (uint32_t k = 0; k < 3; ++k, d += 0x10) {
                const int32_t first = h2::rd<int32_t>(d, 0);
                if (first > static_cast<int32_t>(idx)) continue;
                if (static_cast<int32_t>(h2::rd<uint32_t>(d, 0x0C) + static_cast<uint32_t>(first)) > static_cast<int32_t>(idx))
                    return h2::rd<uint32_t>(d, 0x08) + (idx - static_cast<uint32_t>(first)) * 12u;
            }
        }
        base = a1;
        count = a1;
    }
    if (static_cast<int32_t>(count) <= 0) return 0;
    if (static_cast<int32_t>(idx) < static_cast<int32_t>(count)) return base + idx * 12u;
    return 0;
}

} // namespace h2::impl
