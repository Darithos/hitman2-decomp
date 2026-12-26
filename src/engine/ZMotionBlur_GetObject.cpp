// ZMotionBlur::GetObject -- 0x0042F110 -- zboneparticle.cpp: looks up (or allocates) the cache record for the key (a1, a2) in the table of up to 16 record pointers [this + 0x1C + 4*i]
// (count [this+0x46C]); records whose time stamp [rec+0x3C] is more than 0x100 behind the engine time now = [g_pSysInterface + 0x3C] are retired on the way (the live count shrinks and the retired
// pointer is swapped to the end of the table with the xor-swap sequence of the original; swapping is skipped when it is already the last).
//   for (i = 0; i < count; ) { rec = table[i]; if (rec[0] == a1 && rec[1] == a2) goto found;
//                              if ((int32)(now - rec[0xF]) > 0x100) { count = --[this+0x46C]; if (i != count) swap(table[i], table[count]); } else ++i;  count = [this+0x46C]; }
//   if ([this+0x46C] == 16) return 0;   rec = table[count]; [this+0x46C] = count + 1; rec[0] = a1; rec[1] = a2; byte [rec+0x40] = 1;
//   found: if (&rec[0xF] != g_pSysInterface + 0x38) rec[0xF] = [g_pSysInterface + 0x38];    // refresh the time stamp
//   return rec
//
//   uint32_t __thiscall ZMotionBlur_GetObject(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = rec (full) or 0
//   Globals: g_pSysInterface 0x006A8C64 (pointer, used unchecked; +0x3C read once at entry, +0x38 read when the time stamp is refreshed (the global is re-read there, as in the original)).
//   No calls. Verified in the function lab (tests/lab/ZMotionBlur_GetObject.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMotionBlur_GetObject(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t now = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x3C);
    uint32_t n = h2::rd<uint32_t>(self, 0x46C);
    uint32_t i = 0;
    void* rec = nullptr;
    bool found = false;
    if (n != 0) {
        do {
            rec = h2::rdp(self, 0x1C + 4 * i);
            if (h2::rd<uint32_t>(rec, 0) == a1 && h2::rd<uint32_t>(rec, 4) == a2) { found = true; break; }
            if (static_cast<int32_t>(now - h2::rd<uint32_t>(rec, 0x3C)) > 0x100) {
                const uint32_t last = n - 1;
                h2::wr<uint32_t>(self, 0x46C, last);
                if (i != last) {
                    const uint32_t b = h2::rd<uint32_t>(self, 0x1C + 4 * last);
                    const uint32_t a = h2::rd<uint32_t>(self, 0x1C + 4 * i);
                    h2::wr<uint32_t>(self, 0x1C + 4 * i, a ^ b);
                    h2::wr<uint32_t>(self, 0x1C + 4 * h2::rd<uint32_t>(self, 0x46C), h2::rd<uint32_t>(self, 0x1C + 4 * h2::rd<uint32_t>(self, 0x46C)) ^ (a ^ b));
                    h2::wr<uint32_t>(self, 0x1C + 4 * i, h2::rd<uint32_t>(self, 0x1C + 4 * i) ^ h2::rd<uint32_t>(self, 0x1C + 4 * h2::rd<uint32_t>(self, 0x46C)));
                }
            } else {
                ++i;
            }
            n = h2::rd<uint32_t>(self, 0x46C);
        } while (i < n);
    }
    if (!found) {
        const uint32_t cnt = h2::rd<uint32_t>(self, 0x46C);
        if (cnt == 0x10) return 0u;
        rec = h2::rdp(self, 0x1C + 4 * cnt);
        h2::wr<uint32_t>(self, 0x46C, cnt + 1);
        h2::wr<uint32_t>(rec, 0, a1);
        h2::wr<uint32_t>(rec, 4, a2);
        h2::wr<uint8_t>(rec, 0x40, 1);
    }
    void* const timep = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    void* const stamp = static_cast<uint8_t*>(rec) + 0x3C;
    if (stamp != timep) h2::wr<uint32_t>(stamp, 0, h2::rd<uint32_t>(timep, 0));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
}

} // namespace h2::impl
