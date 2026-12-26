// FUN_00598590 -- 0x00598590 -- CMoveAlongPath helper (a1): this[0] = a1; t = ftol([this+0x34] * 1024.0f); this[4] = 0; this[0x10] = (float)(g_pSysInterface[0x38] - t) * (1/1024.0f).
//
//   uint32_t __thiscall FUN_00598590(void* this, uint32_t a1);   // RET 4; EAX = t, the integer the CRT float-to-int helper 0x005A145C returned (nothing writes EAX afterwards)
//
//   mov eax,[esp+4] ; push esi ; mov esi,ecx ; fld [esi+0x34] ; mov [esi],eax ; fmul [0x0063BC20](1024.0f) ; call 0x005A145C (ST0 -> EAX:EDX, truncating) ;
//   mov ecx,[0x006A8C64] ; mov edx,[ecx+0x38] ; sub edx,eax ; mov [esp+8],edx ; fild [esp+8] ; mov [esi+4],0 ; fmul [0x0063B854](1/1024) ; fstp [esi+0x10] ; pop esi ; ret 4
//
// The two x87 chains are asm blocks (the live precision control rounds the product and the conversion); the CRT helper 0x005A145C (FSTCW / FISTP truncation, pure, no globals) is called
// through resolveCall with ST0 as its input. Global: g_pSysInterface 0x006A8C64 (a pointer, read AFTER the call, dereferenced unchecked, field +0x38 an int).
// Verified in the function lab (tests/lab/FUN_00598590.cpp: the real 0x005A145C runs on both sides; FNLAB_PC 24/53). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598590(void* self, void* /*edx*/, uint32_t a1) {
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    uint32_t r;
    __asm {
        mov  esi, self
        mov  eax, a1
        fld  dword ptr [esi + 0x34]
        mov  dword ptr [esi], eax
        fmul dword ptr ds:[0x0063BC20]
        call ftol
        mov  r, eax
    }
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t t = h2::rd<uint32_t>(sys, 0x38) - r;
    h2::wr<uint32_t>(self, 4, 0u);
    __asm {
        mov  esi, self
        fild dword ptr [t]
        fmul dword ptr ds:[0x0063B854]
        fstp dword ptr [esi + 0x10]
    }
    return r;
}

} // namespace h2::impl
