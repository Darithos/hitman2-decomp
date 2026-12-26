// FUN_005e5810 -- 0x005E5810 -- SDL serialised size of the member object: return (m ? m.vf2(this->4) + 4 : 4), m = this->0x1C.
//
//   uint32_t __thiscall FUN_005e5810(void* this);       // plain RET, no stack argument (one caller, 0x005E577D: `mov edi,ecx ... call` inside FUN_005e5770, EAX added to a size)
//
//   m = [this+0x1C] ;  if (m == 0) return 4 ;
//   r = m.vf2([this+4]) ;                       // call [vt+8], ECX = m, one stack argument (inferred from the single push; the receiver's class is not known: no vtable data)
//   return r + 4 ;                              // `add eax,4`: all of EAX
//
// Callee-EAX (R1): EAX at the vf2 call is the vtable pointer (`mov eax,[ecx]`) and a virtual callee may return without writing EAX, then `add eax,4` returns vtable+4: the call goes through a
// naked thunk that loads ECX / EAX / the argument like the original, and the lab mock is a naked EAX pass-through.
// Verified in the function lab (tests/lab/FUN_005e5810.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,m ; mov eax,[ecx] ; push a ; call [eax+8]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5810_Call2(void* /*m*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005e5810(void* self, void* /*edx*/) {
    void* const m = h2::rdp(self, 0x1C);
    if (m == nullptr) return 4u;
    const uint32_t a = h2::rd<uint32_t>(self, 4);
    return F5810_Call2(m, a) + 4u;
}

} // namespace h2::impl
