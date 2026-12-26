// FUN_0042a850 -- 0x0042A850 -- destructor body: install the vtable 0x0063F650 and free the buffer at this+4 (caller ~ZEngineDataBase 0x0041C087: `mov ecx,edi ; call`, then frees the object itself).
//
//   uint32_t __thiscall FUN_0042a850(void* this);                 // plain RET, no stack argument; EAX: see below
//
//   [this+0] = 0x0063F650;
//   p = [this+4];
//   if (p) operator_delete(p);                                    // 0x004029D0: __cdecl, one argument (`push ecx ; call ; pop ecx`); ECX is not read by it
//
// EAX AT THE RET (entry-EAX + callee-EAX rules): when [this+4] is 0 the original never writes EAX, so the caller's EAX comes back: `entryEax` (the hook stub passes it in EDX). Otherwise EAX is
// the result of operator_delete (0x004029D0 returns the EAX of the system heap's slot 3, which writes only AL), and EAX was never touched before that call, so the delete call goes through a
// naked thunk that preloads EAX = entryEax like the original; the lab mock sometimes returns its entry EAX unchanged to prove it. `pop ecx` does not touch EAX.
// Verified in the function lab (tests/lab/FUN_0042a850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov eax, eaxIn ; call fn ; add esp,4      -- a __cdecl function with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0042a850_CallCdeclEax1(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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

uint32_t __fastcall FUN_0042a850(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0063F650u);
    const uint32_t p = h2::rd<uint32_t>(self, 4);
    if (p == 0u) return entryEax;
    return FUN_0042a850_CallCdeclEax1(h2::resolveCall(0x004029D0), entryEax, p);
}

} // namespace h2::impl
