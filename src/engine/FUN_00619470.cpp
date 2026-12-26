// FUN_00619470 -- 0x00619470 -- renderbase.cpp: query a registry value size and then the value through the ADVAPI32 import held in the IAT slot 0x0063B008 (RegQueryValueExA-shaped, __stdcall, 6 arguments).
//
//   uint32_t __thiscall FUN_00619470(void* this, uint32_t a1, uint32_t a2);   // RET 8; the original keeps the API in EBX (the IAT dword is read ONCE at entry)
//
//   L = 1;  sz = a1;                                              // `mov [esp+0x24],1` (the 4-byte local of `push ecx`) and the caller's stack slot of a1 (its ADDRESS is passed)
//   r = api([this+5], a1, 0, &L, 0, &sz);                         // key = UNALIGNED dword [this+5]
//   if (r != 0) return r & 0xFFFFFF00;                            // `xor al,al`: EAX = r with AL cleared
//   r = api([this+5] (re-read), a1, 0, &L, a2, &sz);              // &sz is the SAME storage as in the first call
//   return ((0 - r) & 0xFFFFFF00) | (r == 0 ? 1 : 0);             // `neg eax ; sbb al,al ; inc al`: AL = (r == 0), bits 8..31 = those of -r
// The lab patches the IAT dword with a logging __stdcall mock (the real API never runs). Verified in tests/lab/FUN_00619470.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00619470(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    typedef uint32_t(__stdcall * ApiFn)(uint32_t, uint32_t, uint32_t, uint32_t*, uint32_t, uint32_t*);
    const ApiFn api = reinterpret_cast<ApiFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B008)));
    uint32_t L = 1;
    uint32_t sz = a1;
    uint32_t r = api(h2::rd<uint32_t>(self, 5), a1, 0u, &L, 0u, &sz);
    if (r != 0) return r & 0xFFFFFF00u;
    r = api(h2::rd<uint32_t>(self, 5), a1, 0u, &L, a2, &sz);
    return ((0u - r) & 0xFFFFFF00u) | (r == 0 ? 1u : 0u);
}

} // namespace h2::impl
