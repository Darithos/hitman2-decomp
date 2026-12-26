// FUN_005b7ce0 -- 0x005B7CE0 -- format the argument into the message buffer at this+0x1007 with the format string at 0x00699AA8, then call this->vf7().
//
//   uint32_t __thiscall FUN_005b7ce0(void* this, uint32_t a1);      // RET 4; EAX = whatever the vf7 call leaves (see below); vtable slot only (0x0065F55C), no direct caller
//
//   r = 0x005A1407(this + 0x1007, 0x00699AA8 /* the ADDRESS of a .data format string */, a1);    // CRT sprintf: __cdecl (variadic), `push a1 ; push fmt ; push buf ; call ; add esp,0xC`
//   return this->vf7();                                            // call [vt+0x1C], ECX = this, no stack argument; the vtable is re-read after the sprintf call
//
// Callee-EAX (R1): EAX at the vf7 call is the sprintf result r (`add esp,0xC` and the register moves leave it alone), and the slot (a virtual method of any derived class) may return without
// writing EAX or write only AL, so the call goes through a naked thunk that loads ECX / EDX / EAX like the original (the lab mock sometimes leaks its entry EAX).
// Globals: none accessed (0x00699AA8 is only passed as an address). Verified in the function lab (tests/lab/FUN_005b7ce0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,r ; mov edx,[ecx] ; call [edx+0x1C]   (EAX = the sprintf result at the call; the callee pops nothing)
__declspec(naked) uint32_t __stdcall FUN_005b7ce0_CallVf7(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 1Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005b7ce0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = h2::callCdecl<uint32_t>(0x005A1407, static_cast<uint8_t*>(self) + 0x1007, h2::gaddr(0x00699AA8), a1);
    return FUN_005b7ce0_CallVf7(self, r);
}

} // namespace h2::impl
