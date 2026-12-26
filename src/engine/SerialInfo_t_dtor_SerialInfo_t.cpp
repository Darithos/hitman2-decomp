// SerialInfo_t_dtor_SerialInfo_t (~SerialInfo_t) -- 0x005DE610 -- destructor body: set the vtable 0x00648118; when the byte [this+0x14] is 0 and the pointer [this+4] is not null, free it with 0x005F4400.
//
//   uint32_t __thiscall ~SerialInfo_t(void* this);                  // plain RET, no stack argument; EAX see below
//
//   al = [this+0x14];  [this] = 0x00648118;
//   if (al == 0 && [this+4] != 0) return 0x005F4400([this+4]);      // __cdecl, one stack argument (`push ecx ; call ; pop ecx`), plain RET
//   return (entryEax & 0xFFFFFF00) | al;
// EAX AT THE RET: `mov al,[ecx+0x14]` writes only AL, so on the two early exits EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// On the free path EAX is the result of 0x005F4400, which does NOT always write EAX (path 1 returns from the allocator's slot 3 with EAX = its argument, path 2 is `jmp 0x005A0D12`), and
// the EAX at its entry is (entryEax & 0xFFFFFF00) | al: the call goes through a naked preload thunk that loads that EAX first (callee-EAX rule); the lab mock is a naked pass-through.
// Verified in the function lab (tests/lab/SerialInfo_t_dtor_SerialInfo_t.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov edx,fn ; mov eax,eaxIn ; push p ; call edx ; add esp,4 ; ret 12   -- a __cdecl one-argument callee entered with a chosen EAX
__declspec(naked) uint32_t __stdcall SerialDtor_CallCdeclEax1(uintptr_t /*fn*/, uint32_t /*p*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall SerialInfo_t_dtor_SerialInfo_t(void* self, uint32_t entryEax) {
    const uint8_t al = rd<uint8_t>(self, 0x14);
    const uint32_t eax = (entryEax & 0xFFFFFF00u) | al;
    wr<uint32_t>(self, 0, 0x00648118u);
    if (al == 0) {
        const uint32_t p = rd<uint32_t>(self, 4);
        if (p != 0)
            return SerialDtor_CallCdeclEax1(h2::resolveCall(0x005F4400), p, eax);
    }
    return eax;
}

} // namespace h2::impl
