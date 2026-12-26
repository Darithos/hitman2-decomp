// FUN_00409510 -- 0x00409510 -- mark an action record "released": clear bits 4 and 6 of its flags byte at +0x42 and copy two dwords (record+0x31 <- record+0x2D, then record+0x2D <- sys+0x14).
//
//   uint32_t __stdcall FUN_00409510(void* rec);                     // RET 4, ECX not read (callers 0x00408F49 / 0x004086D2: `push rec ; mov ecx,x ; call`)
//
//   al = rec->0x42 ; if (!(al & 0x10) || rec->0x14 == 0) return;    // EAX = (caller's EAX & 0xFFFFFF00) | al : only AL was written (`entryEax`)
//   rec->0x42 = al & 0xAF ;  a = rec+0x2D ; c = rec+0x31 ; if (c != a) *(uint32_t*)c = *(uint32_t*)a ;
//   s = [0x006A8C64] + 0x14 (g_pSysInterface, unchecked, read AFTER the stores above) ; if (a != s) *(uint32_t*)a = *(uint32_t*)s ;
//   return a;                                                       // EAX = rec + 0x2D (full: `lea eax,[ecx+0x2D]`)
// Global read: 0x006A8C64 (pointer; the aliasing case sys+0x14 == rec+0x2D is driven by the lab).
// Verified in the function lab (tests/lab/FUN_00409510.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00409510(void* /*ecx*/, uint32_t entryEax, void* rec) {
    uint8_t al = h2::rd<uint8_t>(rec, 0x42);
    if ((al & 0x10u) == 0u || h2::rd<uint8_t>(rec, 0x14) == 0u) return (entryEax & 0xFFFFFF00u) | al;
    al = static_cast<uint8_t>(al & 0xAFu);
    h2::wr<uint8_t>(rec, 0x42, al);
    uint8_t* const a = static_cast<uint8_t*>(rec) + 0x2D;
    uint8_t* const c = static_cast<uint8_t*>(rec) + 0x31;
    if (c != a) h2::wr<uint32_t>(c, 0, h2::rd<uint32_t>(a, 0));
    uint8_t* const s = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x14;
    if (a != s) h2::wr<uint32_t>(a, 0, h2::rd<uint32_t>(s, 0));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
}

} // namespace h2::impl
