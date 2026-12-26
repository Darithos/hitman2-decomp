// CSelectList_Close -- 0x00559E10 -- selectlist: close the list window.
//
//   uint32_t __thiscall CSelectList_Close(void* this);       // plain RET, no stack argument, no direct callee, no globals
//   o = vcall(this, slot 33 (+0x84)) ;                        // no stack args; returns an object pointer
//   vcall(o, slot 182 (+0x2D8), this+0x6E, 1) ;               // 2 stack args
//   flag = (uint8) this+0x125 ; this+0x12C = 0 (byte) ;
//   if (flag == 0) { vcall([this+0x6E], slot 50 (+0xC8), 1) ; this+0x12A = 1 (byte) ; }
//   return vcall(this, slot 54 (+0xD8), this+0xD6) ;          // 1 stack arg
//   EAX AT THE RET: the last virtual call's result in full. Callee-EAX rule: that call goes through a naked preload thunk (EAX = the vtable pointer `mov eax,[esi]` at the call); the lab mock of
//   the slot is a naked pass-through. The other calls' results are not returned (EAX overwritten).
// Slots read from the call operands (+0x84, +0x2D8, +0xC8, +0xD8 divided by 4); the vtables of the receiver classes are not known (no constructor store was looked up), arities as pushed.
// Verified in tests/lab/CSelectList_Close.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; push [esp+8] ; call [eax+0xD8]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall Close_Call54(void* /*obj*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xD8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CSelectList_Close(void* self, void* /*edx*/) {
    void* const o = h2::vcall<void*>(self, 33);
    const uint32_t ctl = rd<uint32_t>(self, 0x6E);
    h2::vcall<uint32_t>(o, 182, ctl, 1u);
    const uint8_t flag = rd<uint8_t>(self, 0x125);
    wr<uint8_t>(self, 0x12C, 0);
    if (flag == 0) {
        void* const c = h2::rdp(self, 0x6E);
        h2::vcall<uint32_t>(c, 50, 1u);
        wr<uint8_t>(self, 0x12A, 1);
    }
    const uint32_t v = rd<uint32_t>(self, 0xD6);
    return Close_Call54(self, v);
}

} // namespace h2::impl
