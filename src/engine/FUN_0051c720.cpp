// FUN_0051c720 -- 0x0051C720 -- ZHITMAN2 method (zhitman2.cpp; one caller, OnFootContact at 0x00520422): leave the current contact object (virtual 311) -- when it reports state 3 through its slot 170, tell
// it (0, 0) through slot 171 -- and reset four state bytes.
//
//   uint32_t __thiscall FUN_0051c720(void* this);   // plain RET, no stack argument; EAX = see below
//
//   o = this->vf311();                              // call [vt+0x4DC], no stack argument; EAX = the vtable pointer at the call
//   if (o != 0) {
//       s = o->vf170();                             // call [[o]+0x2A8], no stack argument; ECX = o; EAX = o at the call
//       if (s == 3) o->vf171(0, 0);                 // call [[o]+0x2AC] (vtable re-read), two stack arguments (RET 8); EAX = the vtable pointer at the call
//   }
//   this[+0x1171] = 0;  this[+0x1170] = 0;  this[+0x1173] = 0;  this[+0x1172] = 1;          // bytes
//   return (o == 0) ? 0 : (s != 3) ? s : <vf171 result>;       // EAX is never written afterwards: the last call's result in full (0 when o == 0: `test edi,edi ; jz` with EAX = EDI = 0)
//
// Callee-EAX (R1): the three virtual calls are of unknown classes; every one goes through a naked preload thunk that loads ECX / EAX like the original (vtable pointer / o / vtable pointer), the lab mocks are
// naked pass-throughs. Slots: 0x4DC = 311 on this's own vtable, 0x2A8 = 170 and 0x2AC = 171 on the returned object's vtable.
// Verified in the function lab (tests/lab/FUN_0051c720.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[esi] ; mov ecx,esi ; call [eax+0x4DC]       (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F51C720_Call4DC(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x4DC]
        ret  4
    }
}
// mov edx,[edi] ; mov ecx,edi ; call [edx+0x2A8]       (EAX = o at the call)
__declspec(naked) uint32_t __stdcall F51C720_Call2A8(void* /*o*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, ecx
        call dword ptr [edx + 0x2A8]
        ret  4
    }
}
// mov eax,[edi] ; push 0 ; push 0 ; mov ecx,edi ; call [eax+0x2AC]       (EAX = the vtable pointer at the call; the callee pops 8 bytes)
__declspec(naked) uint32_t __stdcall F51C720_Call2AC(void* /*o*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0
        push 0
        call dword ptr [eax + 0x2AC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0051c720(void* self, void* /*edx*/) {
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(F51C720_Call4DC(self)));
    uint32_t r = 0u;
    if (o != nullptr) {
        r = F51C720_Call2A8(o);
        if (r == 3u) r = F51C720_Call2AC(o);
    }
    h2::wr<uint8_t>(self, 0x1171, 0);
    h2::wr<uint8_t>(self, 0x1170, 0);
    h2::wr<uint8_t>(self, 0x1173, 0);
    h2::wr<uint8_t>(self, 0x1172, 1);
    return r;
}

} // namespace h2::impl
