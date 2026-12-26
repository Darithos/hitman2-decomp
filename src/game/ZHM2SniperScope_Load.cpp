// ZHM2SniperScope::Load -- 0x004CCD90 -- (slot 3 of the vtable 0x00652E70 that the constructor 0x004D1AD4 stores at +0: 0x652E70 + 0xC = 0x00652E7C) clear bit 6 of this->8, ask virtual slot 9
// for a value and hand it, with the argument, to the embedded base at this + 0x72.
//
//   uint32_t __thiscall ZHM2SniperScope_Load(void* this, uint32_t a1);      // RET 4; EAX = (result of 0x004CC9F0 & 0xFFFFFF00) | 1 (`mov al,1`)
//
//   this->0x8 &= 0xFFFFFFBF;                                   // read-modify-write of the dword at +8
//   r = this.vf9();                                            // call [vtable+0x24], no stack argument, ECX = this, EAX = the vtable pointer at the call (slot 9 of 0x652E70 = 0x652E94 = 0x00422720, `lea eax,[ecx+0x34]`)
//   0x004CC9F0(this + 0x72, a1, r);                            // __thiscall, RET 8, ECX = this + 0x72
//   return (EAX & 0xFFFFFF00) | 1;
//
// Callee-EAX: slot 9 is a virtual call whose result is a stack argument of the next call: it goes through a naked thunk that enters it with EAX = the vtable pointer (a subclass may return without
// writing EAX; the lab mock does). 0x004CC9F0 writes EAX itself (it calls 0x004CC9E0, which loads EAX first), so a plain call is exact for it.
// Verified in the function lab (tests/lab/ZHM2SniperScope_Load.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   (slot 9, no stack argument; EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZHM2SniperScope_Load_CallSlot9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHM2SniperScope_Load(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r = ZHM2SniperScope_Load_CallSlot9(self);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004CC9F0, static_cast<uint8_t*>(self) + 0x72, a1, r);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
