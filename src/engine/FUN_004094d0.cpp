// FUN_004094d0 -- 0x004094D0 -- mark an action record "pressed": set bit 4 / clear bit 6 of its flags byte at +0x42 and copy two dwords (record+0x35 <- sys+0x14, after record+0x39 <- record+0x35).
//
//   uint32_t __stdcall FUN_004094d0(void* rec);                     // RET 4, ECX not read (caller 0x00408F3B: `push eax ; mov ecx,esi ; call`: the receiver is ignored)
//
//   al = rec->0x42 ; if ((al & 0x10) || rec->0x14 == 0) return;     // EAX = (caller's EAX & 0xFFFFFF00) | al : only AL was written (`entryEax`)
//   rec->0x42 = (al & 0xBF) | 0x10 ;  a = rec+0x35 ; c = rec+0x39 ; if (c != a) *(uint32_t*)c = *(uint32_t*)a ;
//   s = [0x006A8C64] + 0x14 (g_pSysInterface, unchecked, read AFTER the stores above) ; if (a != s) *(uint32_t*)a = *(uint32_t*)s ;
//   return a;                                                       // EAX = rec + 0x35 (full: `lea eax,[ecx+0x35]`)
// Global read: 0x006A8C64 (pointer; the aliasing case sys+0x14 == rec+0x35 skips the copy and is driven by the lab).
// Verified in the function lab (tests/lab/FUN_004094d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004094d0(void* /*ecx*/, uint32_t entryEax, void* rec) {
    uint8_t al = h2::rd<uint8_t>(rec, 0x42);
    if ((al & 0x10u) != 0u || h2::rd<uint8_t>(rec, 0x14) == 0u) return (entryEax & 0xFFFFFF00u) | al;
    al = static_cast<uint8_t>((al & 0xBFu) | 0x10u);
    h2::wr<uint8_t>(rec, 0x42, al);
    uint8_t* const a = static_cast<uint8_t*>(rec) + 0x35;
    uint8_t* const c = static_cast<uint8_t*>(rec) + 0x39;
    if (c != a) h2::wr<uint32_t>(c, 0, h2::rd<uint32_t>(a, 0));
    uint8_t* const s = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x14;
    if (a != s) h2::wr<uint32_t>(a, 0, h2::rd<uint32_t>(s, 0));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
}

} // namespace h2::impl
