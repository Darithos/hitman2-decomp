// FUN_005e6da0 -- 0x005E6DA0 -- SDL copy of a (dword, word, word) record from a reader object to a writer stream: w.vf11(r.vf9()) ; w.vf9(this->4 as word) ; return w.vf9(this->6 as word).
//
//   uint32_t __thiscall FUN_005e6da0(void* this, void* w, void* r);      // RET 8 (two callers, 0x005E6A95 / 0x005E6AA2: `push esi ; push edi ; lea ecx,[esi+0x94] ; call`)
//
//   vt = [w] ;                                    // `mov ebx,[esi]`: the writer's vtable is read ONCE, before the reader call, and used for the vf11 call
//   v  = r.vf9() ;                                // call [vt+0x24], ECX = r, NO stack argument (inferred: no push), EAX at the call = r's vtable pointer
//   vt[0x2C/4](w, v) ;                            // w.vf11(v), ONE stack argument (inferred), result dead
//   w.vf9((uint16)[this+4]) ;                     // call [vt+0x24] through a re-read vtable, ONE stack argument (zero-extended word), result dead
//   return w.vf9((uint16)[this+6]) ;              // same call, its result is the function's EAX; EAX at the call = the word (`xor eax,eax ; mov ax,[edi+6]`), EDX = the vtable
//
// Callee-EAX (R1): every call goes through a naked thunk that loads ECX / EAX / EDX like the original (the reader result is pushed, the last vf9 result is returned; the others are dead but a
// callee sees the EAX they are entered with).
// The receivers are loaded objects of unknown class: the arities (reader vf9: 0, writer vf9 / vf11: 1) are inferred from the pushes.
// Verified in the function lab (tests/lab/FUN_005e6da0.cpp: naked EAX pass-through mocks). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,r ; mov eax,[ecx] ; call [eax+0x24]            (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __stdcall F6DA0_Read(void* /*r*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
// mov ecx,w ; mov edx,[ecx] ; mov eax,word ; push eax ; call [edx+0x24]        (EAX = the word at the call; the vtable is re-read from w)
__declspec(naked) uint32_t __stdcall F6DA0_Write9(void* /*w*/, uint32_t /*word*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 24h]
        ret  8
    }
}
// mov ecx,w ; mov eax,v ; push eax ; call [vt+0x2C]       (vt = the vtable pointer the original read at its entry (EBX); EAX = v at the call)
__declspec(naked) uint32_t __stdcall F6DA0_Write11(void* /*w*/, void* /*vt*/, uint32_t /*v*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 0Ch]
        push eax
        call dword ptr [edx + 2Ch]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005e6da0(void* self, void* /*edx*/, void* w, void* r) {
    void* const vt = h2::rdp(w, 0);
    const uint32_t v = F6DA0_Read(r);
    F6DA0_Write11(w, vt, v);
    F6DA0_Write9(w, static_cast<uint32_t>(h2::rd<uint16_t>(self, 4)));
    return F6DA0_Write9(w, static_cast<uint32_t>(h2::rd<uint16_t>(self, 6)));
}

} // namespace h2::impl
