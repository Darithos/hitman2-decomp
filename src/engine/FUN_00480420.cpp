// FUN_00480420 -- 0x00480420 -- zlnkwhands.cpp (module guess): when the byte flag at this+0x55 is set, convert the geometry reference at this+0x51 with the helper object kept at
// g_pSysInterface+0x98 (0x00424330, GeomRefToPtr); otherwise 0.
//
//   uint32_t __thiscall FUN_00480420(void* this);    // plain RET, no stack argument (reads ECX first; the callee pops its own argument)
//
//   if ([this+0x55] == 0) return 0;                   // xor eax,eax
//   return 0x00424330([g_pSysInterface+0x98] /*ECX*/, [this+0x51]);    // __thiscall, 1 stack argument
// Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470`, and 0x00428470 starts with `mov eax,[esp+4]` and writes the full EAX on both of its paths (0 or [eax+0x54]); the entry
// EAX of the call is dead, so a plain call keeps the result (same callee as src/items/ZItem_vf177.cpp).
// Pop count of 0x00424330: 1 dword, from the frame: nothing is saved and the plain RET right after the call needs the pushed dword gone (0x00428470 ends in RET 4).
// Reads [this+0x51] before the global, as the original. Global read: 0x006A8C64 (pointer, used unchecked).
// Referenced only as a table slot (table 0x0064ADEC, dword 0x0064ADFC = slot 4); no direct caller.
// Verified in the function lab (tests/lab/FUN_00480420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00480420(void* self, void* /*edx*/) {
    if (h2::rd<uint8_t>(self, 0x55) == 0) return 0u;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x51);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, ref);
}

} // namespace h2::impl
