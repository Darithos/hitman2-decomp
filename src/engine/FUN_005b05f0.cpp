// FUN_005b05f0 -- 0x005B05F0 -- destructor body of a sub-object at this+0x40B4 of the CCom-like class (callers: ~CCom 0x005B1332 `mov ecx,ebx ; call`, and the SEH unwind funclet 0x0063807F
// `jmp 0x005B05F0` with ECX = obj+0x40B4): set the vtable and free the buffer at this+4 through the global allocator.
//
//   uint32_t __thiscall FUN_005b05f0(void* this);        // plain RET, no stack argument (`push eax ... call [vt+0xC] ; ret` : the slot pops its argument; the CRT path does `pop ecx`)
//
//   p = [this+4] ;  [this] = 0x0063B378 ;
//   a = [[0x006643CC]] ;                                 // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the global is read once
//   if (a) return a->vf3(p) ;                            // `mov edx,[ecx] ; call [edx+0xC]` with ECX = a, one stack argument, EAX = p at the call
//   else   return 0x005A0D12(p) ;                        // CRT free: __cdecl, `push eax ; call ; pop ecx`, EAX = p at the call, ECX = 0 (the null allocator)
//
// EAX AT THE RET (R1, callee-EAX): the result of the free call and NOTHING after it. Both callees may return without writing EAX (the allocator's slot 3 tail-jumps around, the CRT free returns after
// `test esi,esi ; jz` with EAX untouched), and the original enters them with EAX = p (the buffer pointer): then bits 0..31 of the return are p. So both calls go through naked thunks that load
// ECX/EDX/EAX like the original (EAX = p). The CRT free address goes through h2::resolveCall (ResEdx, as src/engine/thunk_FUN_005add80.cpp) so the lab can mock it; in the game it is the identity.
// Global: 0x006A8C58 (read, a pointer; declared in the lab test). Verified in the function lab (tests/lab/FUN_005b05f0.cpp: naked EAX pass-through mocks). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005b05f0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_005b05f0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_005b05f0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx,[esp+4](alloc) ; mov eax,[esp+8](p) ; push eax ; mov edx,[ecx] ; call [edx+0xC]      (the slot pops the argument)
__declspec(naked) uint32_t __stdcall FUN_005b05f0_VFree(void* /*alloc*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push eax
        mov  edx, [ecx]
        call dword ptr [edx + 0Ch]
        ret  8
    }
}
// mov eax,[esp+4](p) ; xor ecx,ecx ; push eax ; call 0x005A0D12 (cdecl) ; pop ecx
__declspec(naked) uint32_t __stdcall FUN_005b05f0_CrtFree(uint32_t /*p*/) {
    __asm {
        mov  eax, [esp + 4]
        push eax
        push 0x005A0D12
        call FUN_005b05f0_ResEdx
        xor  ecx, ecx
        call edx
        pop  ecx
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005b05f0(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0, 0x0063B378u);
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc) return FUN_005b05f0_VFree(alloc, p);
    return FUN_005b05f0_CrtFree(p);
}

} // namespace h2::impl
