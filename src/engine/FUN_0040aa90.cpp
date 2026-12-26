// FUN_0040aa90 -- 0x0040AA90 -- destructor body: run 0x0040AD80(this) and then free the block at this+8 when it is non-null.
//
//   uint32_t __thiscall FUN_0040aa90(void* this);                   // plain RET, no stack argument (caller 0x0040A29E: `mov ecx,esi ; call`)
//
//   r = 0x0040AD80(this)                      // __thiscall, no stack argument; it may return WITHOUT writing EAX (its [this+0x11] == 0 path): EAX = the caller's EAX at the call = our entry EAX
//   p = this->8 ; if (p == 0) return r ;      // EAX = r
//   return operator_delete(p) ;               // 0x004029D0, __cdecl 1 argument; EAX at the call = r (nothing writes EAX between); the callee itself can return the caller's EAX unchanged
//                                             //   (its `jmp 0x005A0D12` path), so the result is r or whatever the allocator leaves
// EAX RULE (callee-EAX): both calls go through naked thunks that load EAX like the original does (ThisEax: ECX = this, EAX = entryEax; CdeclEax: EAX = r), and `entryEax` is the second parameter
// (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_0040aa90.cpp: both callees mocked with naked EAX pass-throughs). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,self ; mov eax,eaxIn ; call fn (a __thiscall callee without stack arguments, `fn` = the lab-resolvable address)
__declspec(naked) uint32_t __stdcall FUN_0040aa90_ThisEax(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        ret 12
    }
}
// mov eax,eaxIn ; push arg ; call fn ; add esp,4   (a __cdecl callee with one stack argument)
__declspec(naked) uint32_t __stdcall FUN_0040aa90_CdeclEax(uintptr_t /*fn*/, uint32_t /*eaxIn*/, void* /*arg*/) {
    __asm {
        mov edx, [esp + 4]
        mov eax, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add esp, 4
        ret 12
    }
}
} // namespace

uint32_t __fastcall FUN_0040aa90(void* self, uint32_t entryEax) {
    const uint32_t r = FUN_0040aa90_ThisEax(h2::resolveCall(0x0040AD80), self, entryEax);
    void* const p = h2::rdp(self, 8);
    if (p == nullptr) return r;
    return FUN_0040aa90_CdeclEax(h2::resolveCall(0x004029D0), r, p);
}

} // namespace h2::impl
