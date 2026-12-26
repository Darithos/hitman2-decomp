// FUN_005e5aa0 -- 0x005E5AA0 -- SDL read of four sub-records: s.vf16(this), s.vf16(this+0xC), s.vf16(this+0x18), s.vf16(this+0x24); EAX = the last result.
//
//   uint32_t __thiscall FUN_005e5aa0(void* this, void* s);      // RET 4 (one caller, 0x005E57F9: `mov ecx,[edi+0x24] ; push esi ; call`)
//
//   s.vf16(this) ; s.vf16(this+0xC) ; r3 = s.vf16(this+0x18) ; return s.vf16(this+0x24) ;     // call [vt+0x40], ECX = s, ONE stack argument each (RET 4: the stub 0x005E74B0 of the
//                                                                                              // base vtable at slot 16 pops 4); the vtable is re-read from s before every call but the first
//
// Callee-EAX (R1): EAX at the calls is the vtable pointer / this+0xC / this+0x18 / the third result (nothing writes EAX in between), and a virtual callee may return without writing EAX, so all
// four calls go through one naked thunk that loads ECX / EDX / EAX like the original (only the third result reaches the function's EAX through the fourth call).
// Verified in the function lab (tests/lab/FUN_005e5aa0.cpp: naked EAX pass-through mocks). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,s ; mov edx,[ecx] ; mov eax,eaxIn ; push p ; call [edx+0x40]      (EAX = what the original has in EAX at that call)
__declspec(naked) uint32_t __stdcall F5AA0_Call(void* /*s*/, void* /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 0Ch]
        push dword ptr [esp + 8]
        call dword ptr [edx + 40h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005e5aa0(void* self, void* /*edx*/, void* s) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    F5AA0_Call(s, self, h2::rd<uint32_t>(s, 0));                                       // EAX = the vtable pointer (`mov eax,[esi]`)
    F5AA0_Call(s, b + 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0xC)));   // EAX = this+0xC (`lea eax,[edi+0xC]`)
    const uint32_t r3 = F5AA0_Call(s, b + 0x18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0x18)));
    return F5AA0_Call(s, b + 0x24, r3);
}

} // namespace h2::impl
