// FUN_005f4400 -- 0x005F4400 -- operator_delete: free a block through the global allocator object, or through the CRT free when there is none.
//
//   uint32_t __cdecl FUN_005f4400(void* p);                         // plain RET (the caller pops the argument: `push p ; call 0x005f4400 ; add esp,4`); EAX = the callee's result, see below
//
//   cell  = [0x006643CC];                                           // .rdata: holds the ADDRESS of the allocator global 0x006A8C58 (the original reads it once)
//   alloc = [cell];                                                 // the global 0x006A8C58: a pointer to the allocator object, may be null
//   if (alloc) return alloc->vf3(p);                                // `mov eax,[esp+4] ; mov edx,[ecx] ; push eax ; call [edx+0xC]`: ECX = alloc, one stack argument (the slot pops it), EAX = p at the call
//   return 0x005A0D12(p);                                           // `jmp 0x005A0D12` (CRT free, __cdecl): a tail jump with EAX = cell, ECX = 0 (= alloc), the stack as entered
//
// EAX AT THE RET: the callee's, on both paths. The slot-3 target (class of the allocator object not fixed) and the CRT free (0x005A0D12: `test esi,esi ; jz ret` returns the EAX it was entered
// with when p is null) may return WITHOUT writing EAX, so both calls go through naked thunks that enter the callee with the original's EAX (p for the slot, the cell value 0x006A8C58 for free)
// and ECX (alloc / 0); the lab mocks are naked pass-throughs. The tail jump is a call + `add esp,4` + ret here, which is observably the same (same callee, same EAX in and out).
// The callee 0x005A0D12 is resolved through h2::resolveCall (ResEdx, EAX/ECX preserved) so the lab can stand a mock in.
// Callers (all `push ptr ; call 0x005f4400 ; add esp,4`): ~SerialInfo_t at 0x005DE625, the SEH unwind funclets at 0x006381D4.., and the scalar deleting destructors of this module.
// Globals: 0x006643CC (.rdata, real), 0x006A8C58 (read, a pointer: declared in the lab test as a pointer global). Verified in tests/lab/FUN_005f4400.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F4400_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall F4400_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F4400_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,p ; mov ecx,alloc ; mov edx,[ecx] ; push eax ; call [edx+0xC]   (EAX = p at the call, ECX = the allocator object)
__declspec(naked) uint32_t __stdcall F4400_Slot3(void* /*alloc*/, void* /*p*/) {
    __asm {
        mov  eax, [esp + 8]
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0xC]
        ret  8
    }
}
// mov eax,cell ; xor ecx,ecx ; push p ; call 0x005A0D12 ; add esp,4   (EAX = the cell value at the jump, ECX = 0)
__declspec(naked) uint32_t __stdcall F4400_Free(uint32_t /*cell*/, void* /*p*/) {
    __asm {
        mov  eax, [esp + 4]
        xor  ecx, ecx
        push dword ptr [esp + 8]
        push 0x005A0D12
        call F4400_ResEdx
        call edx
        add  esp, 4
        ret  8
    }
}
} // namespace

uint32_t __cdecl FUN_005f4400(void* p) {
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);
    void* const alloc = h2::gp(cell);
    if (alloc) return F4400_Slot3(alloc, p);
    return F4400_Free(cell, p);
}

} // namespace h2::impl
