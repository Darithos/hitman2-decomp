// FUN_00415690 -- 0x00415690 -- trailing-white-space trimmer of a string in ECX (register argument), with a quirk: it starts ON the terminating NUL.
//
//   uint32_t __fastcall FUN_00415690(char* str /*ECX*/);       // no stack argument, plain RET; EAX = the last result of 0x00415630 (0 for an empty string)
//
// p = str + strlen(str);                       // REPNE SCASB with AL = 0
// r = 0;                                       // EAX = 0 from `xor eax,eax` (SCASB does not change it)
// if (p != str) do { r = 0x00415630(*p);       // white-space test, AL tested, called with EAX = the previous r (see below)
//                    if ((r & 0xFF) == 0) break;
//                    *p = 0; --p; } while (p != str);
// return r;
//
// The first character tested is *(str+len) = the NUL itself, which the real 0x00415630 never calls white space, so with the real callee the loop exits at once (a latent bug of the
// game, reproduced: the lab's mocked callee drives the other paths). The function never tests str[0].
// EAX AT THE RET (callee-EAX rule): 0x00415630 writes ONLY AL, so every call returns its EAX-at-the-call with AL replaced; EAX at the first call is 0 and each later call gets the
// previous result. The original returns the full EAX of the last call (or 0 for an empty string): the call goes through a naked thunk that loads EAX = the previous result like the original.
// Convention: ECX = the string (register argument, never written before use), plain RET -> __fastcall(str, edx unused); the original preserves ESI/EDI and clobbers ECX/EDX/EAX.
// Verified in the function lab (tests/lab/FUN_00415690.cpp) with 0x00415630 mocked (leaky: it returns its entry EAX in bits 8..31). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(fn, eaxIn, ch): ECX = ch, EAX = eaxIn, call fn. The callee writes only AL, so the caller's EAX must be what the original had there.
__declspec(naked) uint32_t __stdcall FUN_00415690_CallEax(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*ch*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  ecx, dword ptr [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00415690(uint8_t* str, void* /*edx*/) {
    const uint8_t* e = str;
    while (*e != 0) ++e;                         // REPNE SCASB for the NUL
    uint8_t* p = str + (e - str);
    uint32_t r = 0;
    if (p == str) return r;
    do {
        r = FUN_00415690_CallEax(h2::resolveCall(0x00415630), r, *p);
        if ((r & 0xFFu) == 0u) break;
        *p = 0;
        --p;
    } while (p != str);
    return r;
}

} // namespace h2::impl
