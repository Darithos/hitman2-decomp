// FUN_0049b050 -- 0x0049B050 -- toggle the byte flag this->0x7E and tell this->0x6E (vf46) about the new value.
//
//   uint32_t __thiscall FUN_0049b050(void* this);   // no stack argument, plain RET; EAX = the result of the vf46 call (preloaded EAX, see below)
//
//   z = (this->0x7E == 0);  this->0x7E = z;                 // `test al,al; setz al; mov [ecx+0x7e],al`: only AL is written
//   o = this->0x6E;  o.vf46(EAX);                          // call [vt+0xB8] with ECX = o, ONE stack argument = the full EAX = (entryEax & 0xFFFFFF00) | z (0x0043D240 pops 4)
//   return the vf46 result
//
// Callers: FUN_0049abe0 at 0x0049ACAA (`mov ecx,esi; call 0x49b050`, no pushes, no `add esp`): __thiscall without stack arguments. The pushed value keeps bits 8..31 of the CALLER's
// EAX (setz writes AL only), so `entryEax` is the second parameter; the same value is in EAX when the virtual call starts and the callee (any class: o is a loaded pointer) may return
// without writing EAX, so the call goes through a naked preload thunk and its result is returned unchanged. this->0x6E is not tested for null (the original would fault).
// Verified in the function lab (tests/lab/FUN_0049b050.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,vt ; mov eax,v ; push eax ; call [edx+0xB8]   (EAX at the call = the pushed value)
__declspec(naked) uint32_t __stdcall F9B050_Call46(void* /*obj*/, void* /*vt*/, uint32_t /*v*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call dword ptr [edx + 0xB8]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0049b050(void* self, uint32_t entryEax) {
    const uint32_t z = (h2::rd<uint8_t>(self, 0x7E) == 0) ? 1u : 0u;
    h2::wr<uint8_t>(self, 0x7E, static_cast<uint8_t>(z));
    void* const obj = h2::rdp(self, 0x6E);
    void* const vt = h2::rdp(obj, 0);
    return F9B050_Call46(obj, vt, (entryEax & 0xFFFFFF00u) | z);
}

} // namespace h2::impl
