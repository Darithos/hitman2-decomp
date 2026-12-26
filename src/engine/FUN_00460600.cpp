// FUN_00460600 -- 0x00460600 -- ZAllocMany helper (called by ZAllocMany_vf202 0x004605EE and ZAllocMany_vf183 0x004606AB): restart the timer deadline `this+0x7C = g_pSysInterface->[+0x38] - ftol(this.f[0x72] * [0x0063BC1C])`
// (unless this+0x7C is the address of the function's own pushed-ECX slot: a self-assignment guard that can never be true for a heap object) and then call this.vf22(0x10).   (x87)
//
//   uint32_t __thiscall FUN_00460600(void* this);               // plain RET, no stack argument; EAX = the result of the virtual call (all of EAX is the callee's, see below)
//
//   if (&this->m_7C != &<the slot of the `push ecx` at entry>) {
//       k = ftol(this.f[+0x72] * [0x0063BC1C]);               // fld [esi+0x72] ; fmul [0x0063BC1C] ; call 0x005A145C (__ftol, RET 0, reads no ECX)
//       sys = [0x006A8C64] ;  this.i[+0x7C] = sys.i[+0x38] - k;   // the global is read AFTER the call
//   }
//   return this.vf22(0x10);                                     // mov eax,[esi] ; push 0x10 ; mov ecx,esi ; call [eax+0x58]  (one stack argument; the callee pops it)
//
// Callee-EAX (stricter rule of this wave): the original returns whatever EAX the virtual callee leaves, and EAX AT THE CALL is the vtable pointer (`mov eax,[esi]`). The call goes through a
// naked preload thunk that enters the slot with EAX = [this], ECX = this. The slot's pop count is the one the call site pushes (one argument, RET 4): the vtables_raw.json entry for slot 22
// of the ZAllocMany vtable (0x0043C3D0, RET 8) does not agree with the call site, which cannot be (the original returns with a balanced stack): the receiver's table is not the one the tool reads.
// Global read: 0x006A8C64 (g_pSysInterface, a pointer). `this` is parked in a volatile local across the __ftol call (the callee clobbers ECX/EDX).
// The "address of the pushed-ECX slot" is a volatile local of ours; the path where it equals this+0x7C needs `this` to lie on the stack and is not driven by the lab.
// Verified in the function lab (tests/lab/FUN_00460600.cpp), __ftol and the virtual slot mocked. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; push 0x10 ; call [eax+0x58]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_00460600_Call58(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 10h
        call dword ptr [eax + 58h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00460600(void* self, void* /*edx*/) {
    volatile uintptr_t vself = reinterpret_cast<uintptr_t>(self);
    volatile uint32_t slot = 0;                                   // stands in for the `push ecx` slot the original compares against
    if (vself + 0x7C != reinterpret_cast<uintptr_t>(&slot)) {
        const uintptr_t ftolAddr = h2::resolveCall(0x005A145C);
        int32_t k;
        __asm {
            mov   eax, vself
            fld   dword ptr [eax + 72h]
            fmul  dword ptr ds:[63BC1Ch]
            call  ftolAddr
            mov   k, eax
        }
        void* const sys = h2::gp(0x006A8C64);
        const int32_t base = h2::rd<int32_t>(sys, 0x38);
        h2::wr<int32_t>(reinterpret_cast<void*>(vself + 0x7C), 0, base - k);
    }
    return FUN_00460600_Call58(reinterpret_cast<void*>(vself));
}

} // namespace h2::impl
