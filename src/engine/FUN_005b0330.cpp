// FUN_005b0330 -- 0x005B0330 -- reftab.cpp: counts the unused slots of a reference table and, when a1 is given, tells a1 about each of them.
//   n = [this+0xC];  if (n == 0) return 0;     buf = alloca((n + 3) & ~3) zeroed (`call _chkstk` 0x005A1750 + `rep stosd` / `rep stosb`: n bytes);
//   obj = [this+8];  if (obj) { obj->vf18(&it) (+0x48, 1 arg: the address of a 16-byte stack iterator);  e = obj->vf20(&it) (+0x50, 1 arg; `obj` re-read from [this+8] before the call);
//        while (it[0] != 0) { buf[([this+0x10] & e) - 1] = 1;  e = ([this+8])->vf20(&it) } }       // marks the used slots (index = mask & e, one-based)
//   count = 0;  for (i = 0; i != [this+0xC]; ++i) if (buf[i] == 0) { if (a1) a1->vf1((([this+4])[i] & ~[this+0x10]) + i) (+4, 1 arg);  ++count }       // [this+0xC] is re-read at the end of each round
//   return count
//
//   uint32_t __thiscall FUN_005b0330(void* this, void* a1);   // RET 4;  EAX = count (full: `mov eax,[ebp-4]`) or 0
//   Stack: the 16-byte iterator is the original's frame `sub esp,0x10` (R2: the mocks write all 16 bytes). EBP frame; the alloca'd buffer is a compiler `_alloca` here (the original calls the CRT probe).
//   The results of vf20 are only used as values (no EAX preload); an index (mask & e) - 1 outside [0, n) would write outside the buffer in the original too: never driven. receiver unknown slots 18 / 20 / 1.
//   pad 0x005B03BB(1 nop) / 0x005B03BC(4 `lea esp,[esp]`) before the loop: skipped in C++. No globals.
// Verified in the function lab (tests/lab/FUN_005b0330.cpp). Not hooked into the game.
#include <malloc.h>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0330(void* self, void* /*edx*/, void* a1) {
    const uint32_t n0 = h2::rd<uint32_t>(self, 0x0C);
    if (n0 == 0) return 0u;
    uint8_t* const buf = static_cast<uint8_t*>(_alloca((n0 + 3u) & ~3u));
    std::memset(buf, 0, n0);
    uint32_t it[4];
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    void* const obj = h2::rdp(self, 0x08);
    if (obj != nullptr) {
        h2::vcall<uint32_t>(obj, 18, itp);
        uint32_t e = h2::vcall<uint32_t>(h2::rdp(self, 0x08), 20, itp);
        if (it[0] != 0) {
            do {
                const uint32_t idx = h2::rd<uint32_t>(self, 0x10) & e;
                buf[idx - 1] = 1;
                e = h2::vcall<uint32_t>(h2::rdp(self, 0x08), 20, itp);
            } while (it[0] != 0);
        }
    }
    uint32_t count = 0;
    uint32_t i = 0;
    uint32_t total = h2::rd<uint32_t>(self, 0x0C);
    if (total != 0) {
        do {
            if (buf[i] == 0) {
                if (a1 != nullptr) {
                    const uint32_t v = (h2::rd<uint32_t>(h2::rdp(self, 0x04), 4 * i) & ~h2::rd<uint32_t>(self, 0x10)) + i;
                    h2::vcall<uint32_t>(a1, 1, v);
                }
                ++count;
            }
            ++i;
            total = h2::rd<uint32_t>(self, 0x0C);
        } while (i != total);
    }
    return count;
}

} // namespace h2::impl
