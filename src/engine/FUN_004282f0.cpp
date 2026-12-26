// FUN_004282f0 -- 0x004282F0 -- store a value into a ring/hash table: table[ (this->8->0x10) & this->8.vf1() ] = a1 (called once, by GeomPtrToRef at 0x004283AB).
//
//   uint32_t __thiscall FUN_004282f0(void* this, uint32_t a1);     // RET 4; EAX = the result of the virtual call (see below)
//
//   o = this->8 ;  r = o.vf1() ;                                     // call [vt+4], no stack argument, EAX at the call = the vtable pointer
//   mask = this->8->0x10                                              // both fields are RE-READ after the call
//   tbl = this->0xC
//   *(uint32_t*)(tbl + (mask & r) * 4) = a1 ;  return r ;           // `and edx,eax` does not touch EAX: the function returns the callee's EAX
//
// Callee-EAX (R1): vf1 is a virtual method of a loaded object (class unknown): a callee may return without writing EAX, in which case r (and so the table index) is the vtable pointer. The call goes
// through a naked thunk that loads ECX and EAX = [ECX] like the original; the lab mock is a naked pass-through.
// Verified in the function lab (tests/lab/FUN_004282f0.cpp). Not hooked into the game. The arity of slot 1 (0 stack arguments) is inferred from the call site (nothing pushed, plain RET 4 of this
// function balances only so); the receiver class was not identified.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+4]
__declspec(naked) uint32_t __stdcall F82F0_Call1(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004282f0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = F82F0_Call1(h2::rdp(self, 8));
    const uint32_t mask = h2::rd<uint32_t>(h2::rdp(self, 8), 0x10);
    void* const tbl = h2::rdp(self, 0xC);
    h2::wr<uint32_t>(tbl, static_cast<uintptr_t>((mask & r) * 4u), a1);
    return r;
}

} // namespace h2::impl
