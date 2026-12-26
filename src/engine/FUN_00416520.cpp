// FUN_00416520 -- 0x00416520 -- free the block pointed to by the global dword at 0x006A830C and clear the global.
//
//   uint32_t __cdecl FUN_00416520(void);   // no arguments, plain RET; EAX = the result of the free call (0x004029D0)
//
// p = g[0x006A830C]; free(p)  [0x004029D0, __cdecl, 1 arg, the caller pops: `add esp,4`]; g[0x006A830C] = 0.
// Convention: nothing read from ECX or the stack (callers 0x00417B53, 0x00417BA3, 0x00417C84, 0x00417D39 push nothing): a no-argument __cdecl function.
// EAX AT THE RET: the result of the 0x004029D0 call (the `mov [g],0` does not touch EAX). 0x004029D0 can return without writing EAX (its `jmp 0x005A0D12` CRT-free path
// ends with the EAX it was entered with; its allocator slot may leave EAX = the vtable pointer): the original enters it with EAX = p (`mov eax,[g] ; push eax`), so the call goes
// through a naked thunk that loads EAX = p first (FreeEax).
// Verified in the function lab (tests/lab/FUN_00416520.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_00416520_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __cdecl(p, eaxIn): mov eax,eaxIn ; push p ; call 0x004029D0 ; add esp,4 ; the callee's EAX is returned untouched.
__declspec(naked) uint32_t __cdecl FUN_00416520_FreeEax(uint32_t /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        push 0x004029D0
        call FUN_00416520_Resolve
        add  esp, 4
        mov  edx, eax
        mov  eax, [esp + 8]
        push dword ptr [esp + 4]
        call edx
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __cdecl FUN_00416520() {
    const uint32_t p = h2::g<uint32_t>(0x006A830C);
    const uint32_t r = FUN_00416520_FreeEax(p, p);
    h2::gset<uint32_t>(0x006A830C, 0u);
    return r;
}

} // namespace h2::impl
