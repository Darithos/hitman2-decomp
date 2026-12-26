// FUN_004118f0 -- 0x004118F0 -- create the DirectInput8 interface into [this+0x2A]; on success publish it in the global 0x006A5BD8 and return 1 in AL, on failure run the 0x00411940 cleanup and return 0 in AL.
//
//   uint32_t __thiscall FUN_004118f0(void* this);                 // plain RET, no stack argument; EAX = (callee EAX & 0xFFFFFF00) | AL: only AL is written (xor al,al / mov al,1), see below
//
//   hr = 0x005CD590([[0x006A8C64]+0x7CC], 0x800, 0x0065F7FC, this+0x2A, 0) ;     // __stdcall, 5 stack arguments (the original pops nothing after it); 0x005CD590 is a 6-byte import thunk
//                                                                                  //   (DirectInput8Create(hinst, version 0x800, IID at 0x0065F7FC, &ppv, punkOuter 0)): EAX = HRESULT in full
//   if (hr < 0) { 0x00411940(this) ; return (EAX_of_0x00411940 & 0xFFFFFF00) ; }   // `xor al,al`: EAX bits 8..31 are what 0x00411940 leaves (callee-EAX rule: it is entered with EAX = hr)
//   [0x006A5BD8] = [this+0x2A] ;                                                    // the created interface pointer
//   return (hr & 0xFFFFFF00) | 1 ;                                                  // `mov al,1`
//
// Globals: 0x006A8C64 (g_pSysInterface, read: the module handle at +0x7CC), 0x006A5BD8 (written). The 0x00411940 call goes through a naked preload thunk (ECX = this, EAX = hr).
// Verified in the function lab (tests/lab/FUN_004118f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F118F0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall F118F0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F118F0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx,this ; (EAX = hr) ; call 0x00411940
__declspec(naked) uint32_t __stdcall F118F0_Call1940(void* /*ecx*/, uint32_t /*eaxIn*/) {
    __asm {
        push 0x00411940
        call F118F0_ResEdx
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004118f0(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t hinst = h2::rd<uint32_t>(sys, 0x7CC);
    const uint32_t hr = h2::callStd<uint32_t>(0x005CD590, hinst, 0x800u, 0x0065F7FCu, (uint32_t)((uintptr_t)self + 0x2A), 0u);
    if ((int32_t)hr < 0) {
        const uint32_t r = F118F0_Call1940(self, hr);
        return r & 0xFFFFFF00u;
    }
    h2::gset<uint32_t>(0x006A5BD8, h2::rd<uint32_t>(self, 0x2A));
    return (hr & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
