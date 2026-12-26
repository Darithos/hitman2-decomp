// FUN_00411940 -- 0x00411940 -- release helper of the class with vtable 0x0063BC38 (called by 0x004118F0, 0x00411840 and 0x00417510): when the interface pointer at this+0x2A (an UNALIGNED
// dword, a COM-style object) is set, call its slot 2 (Release) and clear the pointer.
//
//   uint32_t __thiscall FUN_00411940(void* this);   // plain RET; EAX = 0 (no object) or the result of the slot-2 call (callee-EAX, see below)
//
//   p = *(u32*)(this + 0x2A);  if (p == 0) return 0;               // `mov eax,[esi+0x2a] ; test eax,eax ; jz` : EAX = 0
//   r = (*(u32**)p)[2](p);                                         // COM calling pattern: ECX = the VTABLE pointer ([eax]), the object `p` is the ONE stack argument (the callee pops 4)
//   *(u32*)(this + 0x2A) = 0;
//   return r;                                                      // EAX = the slot-2 result
//
// The receiver is NOT in ECX: the original does `mov ecx,[eax] ; push eax ; call [ecx+8]`, so ECX = the vtable pointer and EAX = the object at the call. The callee (an interface
// Release, possibly in a DLL) is not ours: the call goes through a naked thunk with EXACTLY that register state (the lab mock sometimes returns without writing EAX, so EAX = p comes
// back). ARITY of the slot (1 stack argument, popped by the callee) inferred from the original (no cleanup after the call).
// Verified in the function lab (tests/lab/FUN_00411940.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[eax] ; push eax ; call [ecx+8]       (EAX = p, ECX = [p] = the vtable pointer, one stack argument p)
__declspec(naked) uint32_t __stdcall F940_CallRelease(void* /*p*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [eax]
        push eax
        call dword ptr [ecx + 8]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00411940(void* self, void* /*edx*/) {
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x2A)));
    if (p == nullptr) return 0u;
    const uint32_t r = F940_CallRelease(p);
    h2::wr<uint32_t>(self, 0x2A, 0u);
    return r;
}

} // namespace h2::impl
