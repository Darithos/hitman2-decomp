// FUN_00424360 -- 0x00424360 -- enginedatabase.cpp (module guess): when the engine object (g_pSysInterface->0x98) has a non-null dword at +0x5D1F, call
// 0x005BF750(1) on each of the n objects of an array (`ECX = arr[i]`, one stack argument 1). Referenced only as a data dword at 0x0063F580 (no direct caller).
//
//   uint32_t __stdcall FUN_00424360(void** arr, uint32_t n);      // RET 8; ECX is never read (`mov eax,[0x006A8C64]` first, ECX written before use), EDX unread
//
//   eax = ((g_pSysInterface->0x98)->0x5D1F);  if (eax == 0 || n == 0) return eax;
//   i = 0; do { eax = 0x005BF750(arr[i], 1); } while (++i != n);  return eax;
//
// EAX: the loaded dword when it is 0 or when n == 0; else the result of the LAST 0x005BF750 call. 0x005BF750 (__thiscall, RET 4) writes only AL on its
// `[edi+0x58]`-byte paths (0x005BF80D: `mov al,[edi+0x58]` ... `ret 4`), so its EAX bits 8..31 are the EAX it was entered with: the loaded dword for the first call,
// the previous call's result after that. The call goes through a naked thunk that enters it with that EAX (callee-EAX rule), in the original's order.
// The array base and n are read once (the original keeps them in EBX / EDI); arr[i] is re-read from memory each iteration (`mov ecx,[ebx+esi*4]`).
// Verified in the function lab (tests/lab/FUN_00424360.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = ecxv, EAX = eaxIn, one stack argument a, call fn (a __thiscall RET 4 callee); returns the callee's EAX.
__declspec(naked) uint32_t __stdcall FUN_00424360_CallEax(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00424360(void* /*ecx*/, void* /*edx*/, const uint32_t* arr, uint32_t n) {
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    uint32_t eax = h2::rd<uint32_t>(eng, 0x5D1F);
    if (eax == 0u) return eax;
    if (n == 0u) return eax;
    uint32_t i = 0;
    do {
        eax = FUN_00424360_CallEax(h2::resolveCall(0x005BF750), arr[i], eax, 1u);
        ++i;
    } while (i != n);
    return eax;
}

} // namespace h2::impl
