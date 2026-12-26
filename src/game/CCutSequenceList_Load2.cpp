// CCutSequenceList_Load2 -- 0x00493A70 -- second load step of the cut-sequence list (vtable slot, 0x0064BDA4): run the virtual "post-load" slot 35 of this, then resolve the saved
// ref number at this+0x114 through the sub-object at this+0xD4 (its virtual slot 13, 0x34), keep the result at this+0x100 and invalidate this+0x114 (-1). Returns the resolved ref.
//
//   uint32_t __thiscall CCutSequenceList_Load2(void* this);   // plain RET (no stack argument; ECX = this); EAX = the result of the slot-13 call, in full (see below)
//
//   this.vf35();                                          // `mov eax,[esi] ; call [eax+0x8c]`: __thiscall, no stack argument (RET 0); result dead
//   n = [this+0x114];  t = [this+0xD4];                    // loaded in this order AFTER the call (`mov eax,[esi+0x114] ; mov edx,[esi+0xd4]`), t = the sub-object's vtable pointer
//   r = t[0x34/4](this + 0xD4, n);                         // `call [edx+0x34]` (LINKREFTAB::GetRefPtrNr(n)): __thiscall, one stack argument, RET 4
//   [this+0x100] = r;  [this+0x114] = 0xFFFFFFFF;          // both stores AFTER the call; EAX is not touched by the second store
//   return r;                                              // EAX at the ret = the callee's EAX
//
// Callee-EAX: EAX at the slot-13 call is `n` (the value just pushed as the argument; nothing else writes EAX). A callee that returns without writing EAX hands `n` back, and the
// original then stores AND returns it, so the call goes through a naked thunk that loads ECX, EAX = n and the stack argument; the lab mock is a naked pass-through.
// The stack balance of the original (`push eax ; call ; pop esi ; ret` with no cleanup) fixes the arities: slot 35 pops nothing, slot 13 pops 4.
// Verified in the function lab (tests/lab/CCutSequenceList_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- a __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CCutSequenceList_Load2_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall CCutSequenceList_Load2(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 0x8C / 4);
    const uint32_t n = h2::rd<uint32_t>(self, 0x114);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0xD4)));
    const uint32_t r = CCutSequenceList_Load2_CallThisEax1(reinterpret_cast<uintptr_t>(vt[0x34 / 4]),
                                                           static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xD4u, n, n);
    h2::wr<uint32_t>(self, 0x100, r);
    h2::wr<uint32_t>(self, 0x114, 0xFFFFFFFFu);
    return r;
}

} // namespace h2::impl
