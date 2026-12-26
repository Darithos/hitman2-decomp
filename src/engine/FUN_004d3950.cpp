// FUN_004d3950 -- 0x004D3950 -- elevator-panel helper (vtable slot 0x0065312C): release the block pointed to by the dword at this+0x72 with operator delete, when it is not null.
// Data reference only (0x0065312C), no direct caller.
//
//   uint32_t __thiscall FUN_004d3950(void* this);      // plain RET, no stack argument; EAX = 0 when [this+0x72] == 0, else the result of operator delete (0x004029D0)
//
//   p = [this+0x72];  if (p) 0x004029D0(p);           // operator_delete: __cdecl, `push eax ; call ; pop ecx` (the callee does not pop)
//   return p ? <EAX left by 0x004029D0> : 0;
//
// Callee-EAX: 0x004029D0 (`mov ecx,[0x6A8C58] ; test ecx,ecx ; jz -> jmp 0x005A0D12 (CRT free) ; ... call [eax+0xC] ; ret`) writes EAX with the allocator vtable pointer on one path, but its
// other path and the called methods may leave EAX untouched: the original's EAX at the call is p (`mov eax,[ecx+0x72]` ; `push eax`), so the call goes through a naked thunk that loads
// EAX = p like the original (F3950_CallDelete) and the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/FUN_004d3950.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,p ; push p ; call fn ; add esp,4 ; ret      -- a __cdecl original with one stack argument, entered with EAX = p (EDX is clobbered: the callee never reads it before writing it)
__declspec(naked) uint32_t __cdecl F3950_CallDelete(uintptr_t /*fn*/, uint32_t /*p*/) {
    __asm {
        mov  eax, [esp + 8]
        push eax
        mov  edx, [esp + 8]
        call edx
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_004d3950(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x72);
    if (p == 0u) return 0u;
    return F3950_CallDelete(h2::resolveCall(0x004029D0), p);
}

} // namespace h2::impl
