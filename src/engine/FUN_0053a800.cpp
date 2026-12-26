// FUN_0053a800 -- 0x0053A800 (guimain.cpp; vtable-only, no direct caller found) -- forward `a1` to the object at this+0xC28, clear bit 2 of this+0xD6B, set bit 4 of this+0xD6A and
// call virtual slot 205 (vtable +0x334, argument 1) on `a1`.
//
//   uint32_t __thiscall FUN_0053a800(void* this, void* a1);      // RET 4; EAX = the result of a1->vf205(1) (all of EAX as that call leaves it)
//
//   0x005633B0(this->0xC28, a1);                  // __thiscall, 1 stack argument; the thunk `mov ecx,[ecx+0x621] ; mov eax,[ecx] ; jmp [eax+0xC0]` (its target pops 4: the caller does not
//                                                 // clean up); result ignored (EAX is reloaded below)
//   this->0xD6B &= 0xFB;  this->0xD6A |= 0x10;    // byte accesses, read after the call
//   return a1->vf205(1);                          // `mov eax,[edi] ; push 1 ; mov ecx,edi ; call [eax+0x334]`
//
// Callee-EAX: EAX at the virtual call is the vtable pointer ([a1]); a slot target may return without writing EAX or write only AL, so the call goes through a naked preload thunk and the
// lab mock is a naked pass-through that sometimes returns its entry EAX. a1 is a loaded pointer (no stored vtable address: the slot is read from the object's own vtable, 0x334 / 4 = 205).
// Verified in the function lab (tests/lab/FUN_0053a800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[edi] ; push 1 ; mov ecx,edi ; call [eax+0x334]
__declspec(naked) uint32_t __stdcall F3A800_Call205(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax + 0x334]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0053a800(void* self, void* /*edx*/, void* a1) {
    h2::callThis<uint32_t>(0x005633B0, h2::rdp(self, 0xC28), a1);
    h2::wr<uint8_t>(self, 0xD6B, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0xD6B) & 0xFB));
    h2::wr<uint8_t>(self, 0xD6A, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0xD6A) | 0x10));
    return F3A800_Call205(a1);
}

} // namespace h2::impl
