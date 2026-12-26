// FUN_005e6de0 -- 0x005E6DE0 -- SDL read of a (dword, word, word) record from a stream: this[0] = 0x005E7880(pair) ; s.vf21(this+4) ; return s.vf21(this+6).
//
//   uint32_t __thiscall FUN_005e6de0(void* this, void* s, uint32_t a2);      // RET 8 (two callers, 0x005E6C07 / 0x005E6C14: `push esi ; push edi ; lea ecx,[esi+0x94] ; call`)
//
//   buf = { s, a2 } ;                              // `lea ecx,[esp+0xC]`: the original hands vf23 the address of its OWN STACK ARGUMENT AREA (8 bytes: the two argument slots), so the
//                                                  // 8-byte pair keeps the argument values wherever the callee writes less than 8 bytes: the local is initialised from the arguments
//   s.vf23(&buf) ;                                 // call [vt+0x5C], ECX = s, ONE stack argument (inferred), EAX at the call = the vtable pointer, result dead; the callee fills the pair
//   v = 0x005E7880(ECX = buf[1], buf[0]) ;         // __thiscall, one stack argument (RET 4), EAX written in full (the receiver is the second dword of the pair)
//   [this] = v ;
//   r1 = s.vf21(this+4) ;                          // call [vt+0x54], ONE stack argument (inferred), EAX at the call = the vtable pointer (`mov eax,[esi]`)
//   return s.vf21(this+6) ;                        // vtable re-read; EAX at the call = r1 (nothing writes EAX in between), EDX = the vtable; its result is the function's EAX
//
// Callee-EAX (R1): all three virtual calls go through naked thunks that load ECX / EDX / EAX like the original (the first vf21 result is the second call's entry EAX and the second result is
// returned; the vf23 result is dead but a callee sees its entry EAX).
// Verified in the function lab (tests/lab/FUN_005e6de0.cpp: naked EAX pass-through mocks, the pair mock writes 0 / 1 / 2 dwords). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,s ; mov eax,[ecx] ; push p ; call [eax+0x54]           (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F6DE0_Call21A(void* /*s*/, void* /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 54h]
        ret  8
    }
}
// mov ecx,s ; mov edx,[ecx] ; mov eax,eaxIn ; push p ; call [edx+0x54]      (EAX = the previous result at the call)
__declspec(naked) uint32_t __stdcall F6DE0_Call21B(void* /*s*/, void* /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 0Ch]
        push dword ptr [esp + 8]
        call dword ptr [edx + 54h]
        ret  12
    }
}
// mov ecx,s ; mov eax,[ecx] ; push buf ; call [eax+0x5C]          (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F6DE0_Call23(void* /*s*/, void* /*buf*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 5Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005e6de0(void* self, void* /*edx*/, void* s, uint32_t a2) {
    uint32_t buf[2] = {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)), a2};
    F6DE0_Call23(s, buf);
    const uint32_t v = h2::callThis<uint32_t>(0x005E7880, reinterpret_cast<void*>(static_cast<uintptr_t>(buf[1])), buf[0]);
    h2::wr<uint32_t>(self, 0, v);
    const uint32_t r1 = F6DE0_Call21A(s, static_cast<uint8_t*>(self) + 4);
    return F6DE0_Call21B(s, static_cast<uint8_t*>(self) + 6, r1);
}

} // namespace h2::impl
