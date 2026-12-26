// FUN_005c93b0 -- 0x005C93B0 -- free `p` through the global allocator (or the CRT free when there is none); a two-argument stdcall-style wrapper whose second argument is popped but never read.
//
//   uint32_t __stdcall-like FUN_005c93b0(void* /*ecx: never read*/, uint32_t p, uint32_t /*unused*/);   // RET 8 (callers FUN_00509580, FUN_005641B0, FUN_005D6260, FUN_005E2310 ...: two pushes, no ECX load)
//
//   cell = [0x006643CC] ; a = [cell] ;                    // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58 (read once); EAX = cell stays loaded on the no-allocator path
//   if (a != 0) { eax = p ; return a->vf3(p) ; }          // call [vt+0xC], ONE stack argument (RET 4), ECX = a; then `ret 8`
//   else        { return 0x005A0D12(p) ; }                // CRT free: __cdecl, `push ecx ; call ; pop ecx ; ret 8`
//
// EAX AT THE RET (R1, callee-EAX): the callee's result, and both callees can leave bits of their entry EAX: the allocator's vf3 (0x0041B8B0) ends `mov al,bl` (EAX = its entry EAX with AL replaced;
// entry EAX here = p, `mov eax,[esp+4]`), and 0x005A0D12 returns at once for a NULL argument without writing EAX (entry EAX here = `cell`, the loaded .rdata value 0x006A8C58). So both calls go
// through naked thunks that load the EAX the original had; the lab mocks are naked pass-throughs (see tests/lab/FUN_005c93b0.cpp).
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005c93b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,alloc ; mov eax,p ; push eax ; mov edx,[ecx] ; call [edx+0xC]       -- vf3(p) with EAX = p at the call (the callee pops its argument: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005c93b0_Vf3Eax(void* /*alloc*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push eax
        mov  edx, [ecx]
        call dword ptr [edx + 0Ch]
        ret  8
    }
}
// mov edx,fn ; mov eax,eaxIn ; push arg ; call edx ; add esp,4     -- an original cdecl callee with ONE stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_005c93b0_CdeclEax1(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005c93b0(void* /*ecx*/, void* /*edx*/, uint32_t p, uint32_t /*unused*/) {
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);
    void* const alloc = h2::gp(cell);
    if (alloc) return FUN_005c93b0_Vf3Eax(alloc, p);
    return FUN_005c93b0_CdeclEax1(h2::resolveCall(0x005A0D12), cell, p);
}

} // namespace h2::impl
