// FUN_005c8340 -- 0x005C8340 -- quadtree.cpp (module guess, census r1225): a __fastcall callback: calls slot 1 (+4) of the object at edx_in+0x44 with ecx_in as its
// one argument and returns AL = 1.
//
//   uint32_t __fastcall FUN_005c8340(void* ecx_in, void* edx_in);   // plain RET, no stack argument; ECX and EDX are both INPUTS (true register convention)
//
//   obj = [edx_in+0x44]; r = obj->vf1(ecx_in); return (r & 0xFFFFFF00) | 1;   // `mov al,1` writes only AL: bits 8..31 are the callee's EAX
//
// Referenced only by a pointer immediate in tracked code (0x00455763: `mov [esp+0x18],0x005C8340` stores it into a callback record before `call 0x005C82E0`,
// the quadtree walk of this module); no direct caller. Convention from the bytes: EDX read first (`mov eax,[edx+0x44]`), ECX read (pushed) before written,
// plain RET with nothing on the stack read. No entryEax: both registers are inputs and EAX is always written (bits 8..31 by the callee, AL by `mov al,1`).
// The callee pops 4 (frame evidence: `push ecx ; call` is followed by `mov al,1 ; ret` with no `add esp`: a callee that popped anything else would make the
// plain RET return through the pushed ECX or the caller's frame). Receiver class unknown (`receiver unknown slot 1`).
// Callee-EAX rule: the virtual call goes through a naked thunk that enters it like the original: EAX = obj (the `mov eax,[edx+0x44]` value), EDX = obj's
// vtable pointer, ECX = obj, ecx_in on the stack (a callee that returns without writing EAX hands back obj's bits 8..31).
// Size 14 (capstone: 0x005C8340..0x005C834D, ends in `ret`). Verified in the function lab (tests/lab/FUN_005c8340.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,obj ; mov edx,[eax] ; push ecx_in ; mov ecx,eax ; call [edx+4]   (EAX = obj, EDX = vtable at the call)
__declspec(naked) uint32_t __stdcall F5c8340_Call1(void* /*obj*/, void* /*arg*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  edx, dword ptr [eax]
        push dword ptr [esp + 8]
        mov  ecx, eax
        call dword ptr [edx + 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005c8340(void* ecx_in, void* edx_in) {
    void* obj = h2::rdp(edx_in, 0x44);
    const uint32_t r = F5c8340_Call1(obj, ecx_in);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
