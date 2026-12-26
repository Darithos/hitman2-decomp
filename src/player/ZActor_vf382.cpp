// ZActor::vf382 -- 0x0046A6E0 -- vf336(1) then vf375(1).
//
//   uint32_t __thiscall ZActor_vf382(ZActor* this);                                                   // RET; RETURNS vf375's EAX (the original leaves it untouched; callers use it)
//
// this.vf336(1);  return this.vf375(1);       (vf336's result is dropped by the C++ view, but see below: it is the EAX that vf375 is entered with)
//
// EAX AT THE TWO VIRTUAL CALLS (callee-leak fix): a virtual method can return after writing only AL (0x00465510 starts `mov al,[esp+4]`) or without writing EAX at all, which hands
// the CALLER's EAX back. The original reaches the calls with
//   vf336(1):  EAX = the vtable pointer (`mov eax,[esi]`, used to address the call),
//   vf375(1):  EAX = the result of the vf336 call (only `mov edx,[esi] ; push 1 ; mov ecx,esi` sit between the calls),
// and the function ends right after the vf375 call, so its own result is vf375's EAX (including whatever bits of its entry EAX vf375 left alone). A plain C++ vcall returns whatever
// EAX the compiler happened to hold, so both calls go through a naked thunk (ZActor_vf382_CallEax1) that loads ECX, EAX and the stack argument like the original.
//
// Verified in the function lab (tests/lab/ZActor_vf382.cpp), full EAX compared; both slot mocks are naked EAX pass-throughs that sometimes return without writing EAX, sometimes
// write only AL, sometimes write all of EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZActor_vf382_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t vslot(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
} // namespace

uint32_t __fastcall ZActor_vf382(void* self, void* /*edx*/) {
    const uint32_t vt = rd<uint32_t>(self, 0);                                                             // mov eax,[esi]: also the EAX at the vf336 call
    const uint32_t r336 = ZActor_vf382_CallEax1(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 336u * 4u), u32(self), vt, 1u);
    return ZActor_vf382_CallEax1(vslot(self, 375), u32(self), r336, 1u);                                   // EAX at the vf375 call = the vf336 result; vtable re-read like the original
}

} // namespace h2::impl
