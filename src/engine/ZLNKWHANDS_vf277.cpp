// ZLNKWHANDS vtable slot 277 -- 0x00482D70 -- a stub that forwards to the global handler pointer [0x006A8C88] (g_pInt3Handler): the compiler's "pure virtual / unimplemented slot" thunk.
//
//   uint32_t __thiscall ZLNKWHANDS_vf277(ZLNKWHANDS* this, uint32_t arg);        // RET 4
//
//   mov eax,[0x006A8C88] ; test eax,eax ; jz L ; call eax ; ret 4 ; L: int3
//   h = [0x006A8C88];                       // global read once
//   if (h) return h();                      // `call eax`: ECX = this and EDX are the caller's, EAX = h. The handler is entered with the stack [ret-to-thunk][ret-to-caller][arg]:
//                                           // it takes NO arguments of its own and returns with a plain RET to the thunk, whose `ret 4` then drops the caller's return address
//                                           // and `arg`: what the handler sees at [esp+4] is the thunk's CALLER's return address (it identifies which slot was hit), [esp+8] = arg.
//   INT3;                                   // h == 0: break, then (when resumed) execution FALLS THROUGH to the bytes after the function: `c2 04 00` = `ret 4`; EAX = 0 there
//                                           // (EAX was tested zero), so the function returns 0 and pops `arg`.
//
// EAX AT THE RET: the handler's EAX on the call path (the handler is NOT known to write EAX on every path: when it leaves EAX alone the result is h itself), so the call goes through a
// naked helper that loads ECX, EDX and EAX = h exactly like the original and rebuilds the handler's visible stack ([ra][arg]; ra = _ReturnAddress() of this function, which is the game
// caller's return address because the hook stub reaches us by a plain `jmp` for this function: the original reads/clobbers ECX/EDX through `call eax`, so no register-preserving wrapper
// is generated), then drops both again; the INT3 path returns 0.
// Unchecked by the lab (it cannot see them): the real handler's behaviour (the lab handler is a mock), anything the handler reads beyond [esp+8] (our stack below the caller's frame
// differs from the original's: hook stub + this function + helper), registers other than ECX/EDX/EAX that a real handler may expect, and that _ReturnAddress() is the game caller's in the
// hooked game (it is the test's thunk in the lab; the test calls both sides through the same thunk). The INT3 path (null handler) runs under a vectored breakpoint handler of the test.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf277.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// stdcall(self, edx, h, ra, arg): ECX = self, EDX = edx, EAX = h, handler stack [ra][arg]; h == 0: INT3 and return 0 (EAX = 0).
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf277_CallHandler(void* self, uint32_t edx, uint32_t h, uint32_t ra, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        test eax, eax
        jz   L_int3
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call eax
        add  esp, 8
        ret  20
    L_int3:
        int  3
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf277(void* self, void* edx, uint32_t arg) {
    const uint32_t ra = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_ReturnAddress()));
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    return ZLNKWHANDS_vf277_CallHandler(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(edx)), h, ra, arg);
}

} // namespace h2::impl
