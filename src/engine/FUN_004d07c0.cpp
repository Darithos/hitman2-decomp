// FUN_004d07c0 -- 0x004D07C0 -- (slot 3 of the vtable 0x00652D00 that the constructor 0x004D17CB stores at +0: 0x652D00 + 0xC = 0x00652D0C) clear bit 6 of this->8, ask virtual slot 9 for a value
// and hand it, with the argument, to 0x004CE330 of the embedded base at this + 0x72.
//
//   uint32_t __thiscall FUN_004d07c0(void* this, uint32_t a1);      // RET 4; EAX = (result of 0x004CE330 & 0xFFFFFF00) | 1 (`mov al,1`)
//
//   this->0x8 &= 0xFFFFFFBF;                                   // read-modify-write of the dword at +8
//   r = this.vf9();                                            // call [vtable+0x24], no stack argument, ECX = this, EAX = the vtable pointer at the call (slot 9 of 0x652D00 = 0x652D24 = 0x00422720)
//   0x004CE330(this + 0x72, a1, r);                            // __thiscall, RET 8, ECX = this + 0x72
//   return (EAX & 0xFFFFFF00) | 1;
//
// Callee-EAX: slot 9 goes through a naked thunk that enters it with EAX = the vtable pointer (its result is a stack argument of the next call; the lab mock sometimes returns it untouched).
// 0x004CE330 writes EAX itself (`mov eax,[esp+0xc]` first thing, `mov al,1` at the end), so a plain call is exact for it.
// Verified in the function lab (tests/lab/FUN_004d07c0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   (slot 9, no stack argument; EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_004d07c0_CallSlot9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004d07c0(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r = FUN_004d07c0_CallSlot9(self);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004CE330, static_cast<uint8_t*>(self) + 0x72, a1, r);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
