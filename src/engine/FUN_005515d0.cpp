// FUN_005515d0 -- 0x005515D0 -- optionsmenu.cpp: a two-way command handler. a1 == 0: obj = this.vf33(); obj.vf185().  a1 == 1: obj = this.vf33(); obj.vf183(this[0xBD]).  Any other a1: nothing.
//
//   uint32_t __thiscall FUN_005515d0(void* this, uint32_t a1);   // RET 4; EAX = (EAX_before & 0xFFFFFF00) because of the final `xor al,al`, where EAX_before is
//                                                                //   a1 == 0: the result of the vf185 call;   a1 == 1: the result of the vf183 call;   otherwise a1 - 1
//
// Slots (read from [this] / [obj]; the vtable 0x0063F508 is the one the sibling constructors 0x005525E0.. store, but the receiver of the slot-33 call is `this`, whose class is not known from this
// function; the obj returned by vf33 is another class): +0x84 = 33, +0x2E4 = 185, +0x2DC = 183. vf33 has no stack argument; vf185 none; vf183 one (this[0xBD], read AFTER the vf33 call).
// Callee-EAX rule: every virtual call's result can reach EAX, so all three go through naked preload thunks with the original's EAX at the call: a1 == 0 path: vf33 EAX = 0 (a1 - 0), vf185 EAX = obj;
// a1 == 1 path: vf33 EAX = the vtable pointer (`mov eax,[esi]`), vf183 EAX = obj. The lab mocks of vf185 / vf183 are naked pass-throughs.
// Verified in the function lab (tests/lab/FUN_005515d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[obj] ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x84]
__declspec(naked) uint32_t __stdcall F5D0_Vf33(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x84]
        ret  8
    }
}
// mov edx,[eax] ; mov ecx,eax ; call [edx+0x2E4]     (EAX = obj)
__declspec(naked) uint32_t __stdcall F5D0_Vf185(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x2E4]
        ret  4
    }
}
// mov ecx,[this+0xBD] ; mov edx,[eax] ; push ecx ; mov ecx,eax ; call [edx+0x2DC]     (EAX = obj)
__declspec(naked) uint32_t __stdcall F5D0_Vf183(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x2DC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005515d0(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 == 0u) {
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(F5D0_Vf33(self, 0u)));
        const uint32_t r = F5D0_Vf185(obj);
        return r & 0xFFFFFF00u;
    }
    if (a1 == 1u) {
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(F5D0_Vf33(self, h2::rd<uint32_t>(self, 0u))));
        const uint32_t arg = h2::rd<uint32_t>(self, 0xBDu);
        const uint32_t r = F5D0_Vf183(obj, arg);
        return r & 0xFFFFFF00u;
    }
    return (a1 - 1u) & 0xFFFFFF00u;
}

} // namespace h2::impl
