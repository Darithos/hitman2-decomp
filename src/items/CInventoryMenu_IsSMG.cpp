// CInventoryMenu::IsSMG -- 0x00549E90 -- inventorymenu.cpp: is the item whose id is stored at *a1 a "SMG" item? Look the item up through the engine (0x00424330 on [g_pSysInterface+0x98]) and
// match its name string (the item's dword at +4, or the default string 0x00684A94 when that is null) against the pattern at 0x006923B8 with the wildcard matcher 0x005B2020.
//
//   uint32_t __stdcall CInventoryMenu_IsSMG(const uint32_t* a1);       // RET 4, no ECX (ECX is written first): written __fastcall(ecx, edx, a1)
//
//   item = 0x00424330([[0x006A8C64]+0x98], *a1);                       // __thiscall, ONE stack argument (a tail jmp into 0x00428470, RET 4); the result is a pointer or 0
//   if (item == 0) return 0;                                           // `xor al,al` with EAX already 0: all of EAX is 0
//   name = [item+4];  if (name == 0) name = 0x00684A94;                // `mov eax,[eax+4] ; test ; jnz ; mov eax,0x684a94`
//   r = 0x005B2020(name /*ECX*/, 0x006923B8 /*EDX*/);                  // register convention (ECX = name, EDX = pattern), plain RET; r == 0 means "matches"
//   return ((0 - r) & 0xFFFFFF00) | (r == 0 ? 1 : 0);                  // `neg eax ; sbb al,al ; inc al`: AL = (r == 0), bits 8..31 = those of -r
//
// EAX (R1): the original defines only AL at the end (`sbb al,al ; inc al`) and leaves bits 8..31 as `neg eax` made them (-r): reproduced exactly as above, not as a bool.
// Callee-EAX: 0x005B2020 writes EAX on every path (xor eax,eax / or eax,-1 / a result), read in its asm. Globals: 0x006A8C64 (pointer, unchecked). Callers: FUN_00549590 0x005495F2 and
// FUN_005497B0 0x00549882 (both push one argument, RET 4 pops it). Verified in tests/lab/CInventoryMenu_IsSMG.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CInventoryMenu_IsSMG(void* /*ecx*/, void* /*edx*/, const void* a1) {
    const uint32_t id = h2::rd<uint32_t>(a1, 0);
    void* const sys = h2::gp(0x006A8C64);
    void* const item = h2::callThis<void*>(0x00424330, h2::rdp(sys, 0x98), id);
    if (item == nullptr) return 0u;
    uint32_t name = h2::rd<uint32_t>(item, 4);
    if (name == 0u) name = 0x00684A94u;
    const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005B2020))(name, 0x006923B8u);
    return ((0u - r) & 0xFFFFFF00u) | (r == 0u ? 1u : 0u);
}

} // namespace h2::impl
