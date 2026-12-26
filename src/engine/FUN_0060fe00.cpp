// FUN_0060fe00 -- 0x0060FE00 -- zcollisionbox.cpp: appends (or, when the table is full, reuses record 0 of) a 0x48-byte collision record to the table a, fills it from the source b and slot idx, then reorders its dwords by type.
//
//   uint32_t __stdcall FUN_0060fe00(void* a, void* b, uint32_t type, uint32_t idx);   // RET 0x10: ECX / EDX not read (ECX = [esp+4] first), kept as __fastcall(ecx, edx, a, b, type, idx)
//
//   n = [a]; rec = a + 0x10 (if n == 3: record 0, n unchanged) else rec = a + 0x10 + n * 0x48, [a] = n + 1
//   zero the 18 dwords of rec (rep stosd);  [rec+0x38] = [b+0x10];  [rec] = type;  [rec+0x40] = [b+0xC];  [rec+0x3C] = [b+8];  byte [rec+0x44] = 0;  [rec+4] = [b+4] + idx
//   src = b + 0x14 + 12 * idx;  [rec+8 .. +0x28] = the 9 dwords at src (dword by dword, ascending)
//   switch (type - 2)  (unsigned, 0..0x1E; the byte table at 0x0060FF1C maps the index to a case, the dword table at 0x0060FF08 holds the case targets)
//     type 2   -> [rec+8..+0x1C] = [rec+0x14..+0x28]       (6 dwords shifted down; 0x0060FEB9)
//     type 4   -> [rec+0x14..+0x1C] = [rec+8..+0x10]; [rec+8..+0x10] = [rec+0x20..+0x28]       (0x0060FEE0)
//     type 16  -> [rec+8..+0x10] = [rec+0x14..+0x1C]       (0x0060FEA4)
//     type 32  -> [rec+8..+0x10] = [rec+0x20..+0x28]       (0x0060FEF2: the tail of the type 4 block)
//     anything else: nothing more
//
// EAX AT THE RET (full, all paths define it): the last dword the path loads into EAX: type 2 / 4 / 32: [rec+0x24]; type 16: [rec+0x1C] (as loaded, before the next store); the default path: type - 2 (`lea eax,[esi-2]`).
// jump table -> switch.   `rep stosd` -> a loop zeroing 18 dwords (DF clear).   Table count n > 3 is not a case the game reaches and is not driven.
// Verified in the function lab (tests/lab/FUN_0060fe00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0060fe00(void* /*ecx*/, void* /*edx*/, void* a, void* b, uint32_t type, uint32_t idx) {
    uint32_t n = h2::rd<uint32_t>(a, 0);
    uint8_t* rec = static_cast<uint8_t*>(a) + 0x10;
    if (n != 3) {
        rec += n * 0x48u;
        h2::wr<uint32_t>(a, 0, n + 1);
    }
    for (uint32_t i = 0; i < 18; ++i) h2::wr<uint32_t>(rec, 4 * i, 0);
    h2::wr<uint32_t>(rec, 0x38, h2::rd<uint32_t>(b, 0x10));
    h2::wr<uint32_t>(rec, 0x00, type);
    h2::wr<uint32_t>(rec, 0x40, h2::rd<uint32_t>(b, 0x0C));
    h2::wr<uint32_t>(rec, 0x3C, h2::rd<uint32_t>(b, 0x08));
    h2::wr<uint8_t>(rec, 0x44, 0);
    h2::wr<uint32_t>(rec, 0x04, h2::rd<uint32_t>(b, 0x04) + idx);
    const uint8_t* const src = static_cast<const uint8_t*>(b) + (idx * 3u) * 4u + 0x14u;
    for (uint32_t i = 0; i < 9; ++i) h2::wr<uint32_t>(rec, 0x08 + 4 * i, h2::rd<uint32_t>(src, 4 * i));
    uint32_t eax = type - 2u;
    if (eax > 0x1Eu) return eax;
    switch (eax) {
    case 0:                                                           // type 2
        for (uint32_t i = 0; i < 6; ++i) {
            const uint32_t v = h2::rd<uint32_t>(rec, 0x14 + 4 * i);   // the original alternates EAX (even) / ECX (odd): the last EAX load is [rec+0x24] (i = 4)
            h2::wr<uint32_t>(rec, 0x08 + 4 * i, v);
            if ((i & 1) == 0) eax = v;
        }
        return eax;
    case 2:                                                           // type 4
        for (uint32_t i = 0; i < 3; ++i) h2::wr<uint32_t>(rec, 0x14 + 4 * i, h2::rd<uint32_t>(rec, 0x08 + 4 * i));
        // fall into the type 32 tail
    case 30:                                                          // type 32
        for (uint32_t i = 0; i < 3; ++i) {
            const uint32_t v = h2::rd<uint32_t>(rec, 0x20 + 4 * i);   // ECX, EAX, ECX in the original: the last EAX load is [rec+0x24] (i = 1)
            h2::wr<uint32_t>(rec, 0x08 + 4 * i, v);
            if (i == 1) eax = v;
        }
        return eax;
    case 14:                                                          // type 16
        for (uint32_t i = 0; i < 3; ++i) {
            eax = h2::rd<uint32_t>(rec, 0x14 + 4 * i);
            h2::wr<uint32_t>(rec, 0x08 + 4 * i, eax);
        }
        return eax;
    default:
        return eax;
    }
}

} // namespace h2::impl
