// FUN_005f2280 -- 0x005F2280 -- "is any of three names known?": ask the function-pointer global 0x006CD174 about three string/record addresses in turn and stop at the first yes.
// Direct callers: FUN_005f22da (0x005F22DF: `mov ecx,edi ; call`), FUN_005f2480 (0x005F2501). No register input is read (ECX/EDX unused).
//
//   uint32_t __thiscall-like FUN_005f2280(void);       // plain RET, no stack argument, no register read; the second parameter below is `entryEax`
//
//   r = [0x006CD174](0x0069D3E4);   if (AL(r)) return (r & 0xFFFFFF00) | 1;    // each call: cdecl, ONE stack argument (`push imm ; call [g] ; add esp,4`), the global re-read at every call
//   r = [0x006CD174](0x0069D3D4);   if (AL(r)) return (r & 0xFFFFFF00) | 1;
//   r = [0x006CD174](0x0069D3CC);   if (AL(r)) return (r & 0xFFFFFF00) | 1;
//   return r;                                          // plain `ret` with AL == 0: EAX = the last call's result as it came back
//
// Callee-EAX (R1): the callee (a function pointer filled at runtime) is unknown: it may return without writing EAX, or write only AL. EAX at the FIRST call is the caller's EAX (`entryEax`, the hook
// stub copies it into EDX); at the second/third it is the previous call's result. Every call goes through a naked thunk that enters the callee with that EAX; the lab mock is a pass-through.
// Verified in the function lab (tests/lab/FUN_005f2280.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov eax,eaxIn ; push arg ; call edx ; add esp,4      (cdecl callee, one argument)
__declspec(naked) uint32_t __stdcall FUN_005f2280_Call(uint32_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005f2280(void* /*ecx*/, uint32_t entryEax) {
    uint32_t r = FUN_005f2280_Call(h2::g<uint32_t>(0x006CD174), entryEax, (uint32_t)(uintptr_t)h2::gaddr(0x0069D3E4));
    if ((r & 0xFFu) != 0u) return (r & 0xFFFFFF00u) | 1u;
    r = FUN_005f2280_Call(h2::g<uint32_t>(0x006CD174), r, (uint32_t)(uintptr_t)h2::gaddr(0x0069D3D4));
    if ((r & 0xFFu) != 0u) return (r & 0xFFFFFF00u) | 1u;
    r = FUN_005f2280_Call(h2::g<uint32_t>(0x006CD174), r, (uint32_t)(uintptr_t)h2::gaddr(0x0069D3CC));
    if ((r & 0xFFu) != 0u) return (r & 0xFFFFFF00u) | 1u;
    return r;
}

} // namespace h2::impl
