// FUN_004121e0 -- 0x004121E0 -- sysinputhaptics.cpp: set one of nine dword fields of this (a packed record, odd offsets) by NAME: the name is compared (repe cmpsb, n bytes = string + NUL)
// with nine strings in .rdata and the value is stored in the field that belongs to the first one that matches.
//
//   uint32_t __thiscall FUN_004121e0(void* this, const char* name, uint32_t value);   // RET 8; ECX = this (moved to EDX)
//
//   table (rdata string, compared length, field):  0x0068113C/13 -> +0x4A   0x0068111C/13 -> +0x4E   0x00681104/10 -> +0x52   0x006810DC/17 -> +0x56   0x006810B4/17 -> +0x5A
//                                                  0x0068108C/17 -> +0x5E   0x00681064/17 -> +0x62   0x0068103C/17 -> +0x66   0x0068101C/13 -> +0x6A
//   EAX at the ret (the original's register use, kept exactly): the matches of entries 0, 2, 4, 6 return `value` (EAX = value); the matches of entries 1, 3, 5, 7 return the NAME POINTER (EAX still holds
//   it, the value went through ECX); entry 8 and no match return 0 (`xor eax,eax` before the last compare). The compare stops at the first differing byte, so the name is read no further.
// Convention confirmed from the asm only (ECX read as `mov edx,ecx` before any write, RET 8, two stack arguments); the function has no direct caller in the lab dump (vtable use not checked).
// Verified in the function lab (tests/lab/FUN_004121e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004121e0(void* self, void* /*edx*/, const uint8_t* name, uint32_t value) {
    static const struct Entry { uint32_t str; uint32_t len; uint32_t field; } kTable[9] = {
        {0x0068113C, 13, 0x4A}, {0x0068111C, 13, 0x4E}, {0x00681104, 10, 0x52}, {0x006810DC, 17, 0x56}, {0x006810B4, 17, 0x5A},
        {0x0068108C, 17, 0x5E}, {0x00681064, 17, 0x62}, {0x0068103C, 17, 0x66}, {0x0068101C, 13, 0x6A},
    };
    for (unsigned i = 0; i < 9; ++i) {
        const uint8_t* const s = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(kTable[i].str));
        bool equal = true;
        for (uint32_t k = 0; k < kTable[i].len; ++k) {                       // repe cmpsb: stops at the first difference
            if (s[k] != name[k]) { equal = false; break; }
        }
        if (!equal) continue;
        h2::wr<uint32_t>(self, kTable[i].field, value);
        if (i == 8) return 0u;                                               // `xor eax,eax` before the last compare
        return (i & 1) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name)) : value;
    }
    return 0u;
}

} // namespace h2::impl
