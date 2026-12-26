// FUN_0048a3f0 -- 0x0048A3F0 -- initialiser of an action-event object (action.cpp): stores its parameters into the object and notifies it through a virtual method.
//
//   uint32_t __thiscall FUN_0048a3f0(void* this, A1, A2, A3, A4, A5, A6, A7, A8);   // RET 0x20: eight 4-byte stack arguments
//
// 0x0048A520(this, a1, a2);                    // __thiscall, RET 8 (sets two name strings; result ignored)
// word [this+0x76] = (uint16)a4;  [this+0x72] = a3;  [this+0x78] = a5;
// r = this->vf[0xA4/4 = 41](a6);               // virtual call through the object's own vtable, 1 stack arg; its result stays in EAX
// [this+0x80] = a7;  [this+0x130] = a8;
// EAX = r (full): the callee may leave EAX untouched, so the call goes through a naked preload thunk with EAX = a6 and the vtable pointer in EDX, as in the original.
// Slot 41: this function stores no vtable, the slot number is only the call's displacement 0xA4 / 4.
// Verified in tests/lab/FUN_0048a3f0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,a6 ; mov edx,[ecx] ; push eax ; call [edx+0xA4]   (EAX = a6 at the call)
__declspec(naked) uint32_t __stdcall A3F0_Call41(void* /*obj*/, uint32_t /*a6*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0xA4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0048a3f0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8) {
    h2::callThis<uint32_t>(0x0048A520, self, a1, a2);
    h2::wr<uint16_t>(self, 0x76, static_cast<uint16_t>(a4));
    h2::wr<uint32_t>(self, 0x72, a3);
    h2::wr<uint32_t>(self, 0x78, a5);
    const uint32_t r = A3F0_Call41(self, a6);
    h2::wr<uint32_t>(self, 0x80, a7);
    h2::wr<uint32_t>(self, 0x130, a8);
    return r;
}

} // namespace h2::impl
