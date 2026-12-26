// FUN_005e95e0 -- 0x005E95E0 -- free the pointer stored at this+0: `0x005F4400([this])` (the script VM's free).
//
//   uint32_t __thiscall FUN_005e95e0(void* this);                   // plain RET, no stack argument; EAX = the result of 0x005F4400
//
//   mov eax,[ecx] ; push eax ; call 0x005F4400 ; pop ecx ; ret     // 0x005F4400: __cdecl, one stack argument, plain RET (the stub's `pop ecx` removes it)
// Callee-EAX: 0x005F4400 does not always write EAX (allocator slot 3 may return with EAX = its argument; the other path is `jmp 0x005A0D12`). The EAX at its entry is [this] (the value just
// loaded and pushed): the call goes through a naked preload thunk; the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/FUN_005e95e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;

namespace {
// mov edx,fn ; mov eax,eaxIn ; push p ; call edx ; add esp,4 ; ret 12   -- a __cdecl one-argument callee entered with a chosen EAX
__declspec(naked) uint32_t __stdcall FUN_005e95e0_CallCdeclEax1(uintptr_t /*fn*/, uint32_t /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005e95e0(void* self, void* /*edx*/) {
    const uint32_t p = rd<uint32_t>(self, 0);
    return FUN_005e95e0_CallCdeclEax1(h2::resolveCall(0x005F4400), p, p);
}

} // namespace h2::impl
