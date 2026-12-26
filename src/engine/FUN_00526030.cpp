// FUN_00526030 -- 0x00526030 -- a method of a ZHitmanAction subclass (called from FUN_00526280 0x005263C2 and FUN_00525e50 0x00525F48 / 0x00525FFC, `mov ecx,esi ; call`): ask the hitman object at
// this+0x10 four virtual questions in a row and flag this action as done (this+0x2C = 1).
//
//   uint32_t __thiscall FUN_00526030(void* this);   // plain RET, no stack argument; EAX = the result of the LAST virtual call executed (r2 when its AL is 0, else r4), all of EAX as the callee left it
//
//   h = this[+0x10];
//   r1 = h->vf131();                       // call [vt+0x20C], no argument; EAX at the call = the vtable pointer (`mov eax,[ecx]`)
//   r2 = h->vf115(0x2003E9);               // call [vt+0x1CC], one argument (RET 4); EAX at the call = r1 (nothing writes EAX between: `mov ecx,[esi+0x10] ; mov edx,[ecx]`)
//   if ((uint8_t)r2 != 0) {                // `test al,al`
//       r3 = h->vf408();                   // call [vt+0x660], no argument; EAX at the call = the vtable pointer
//       r4 = h->vf9();                     // call [vt+0x24], no argument; EAX at the call = r3
//       r2 = r4;
//   }
//   this[+0x2C] = 1;   return r2;          // `mov byte ptr [esi+0x2c],1 ; pop esi ; ret`: EAX is whatever the last call left
//
// Callee-EAX: the receiver is a loaded pointer (any class) and each slot may return without writing EAX, so the original's EAX reaches the next call and the return: EVERY call goes through a naked
// preload thunk (ECX, EAX and EDX like the original; the EAX chain r1 -> vf115, r3 -> vf9 is carried by the `eaxIn` parameter). The receiver is re-read from this+0x10 before every call, as in the original.
// Verified in the function lab (tests/lab/FUN_00526030.cpp): naked EAX pass-through mocks on the four slots, full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x20C]                     (EAX = the vtable pointer)
__declspec(naked) uint32_t __stdcall F6030_Call20c(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x20C]
        ret  4
    }
}
// mov edx,[ecx] ; push 0x2003E9 ; call [edx+0x1CC]       (EAX = the previous call's result)
__declspec(naked) uint32_t __stdcall F6030_Call1cc(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x002003E9
        call dword ptr [edx + 0x1CC]
        ret  8
    }
}
// mov eax,[ecx] ; call [eax+0x660]                     (EAX = the vtable pointer)
__declspec(naked) uint32_t __stdcall F6030_Call660(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x660]
        ret  4
    }
}
// mov edx,[ecx] ; call [edx+0x24]                      (EAX = the previous call's result)
__declspec(naked) uint32_t __stdcall F6030_Call24(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x24]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00526030(void* self, void* /*edx*/) {
    const uint32_t r1 = F6030_Call20c(h2::rdp(self, 0x10));
    uint32_t r = F6030_Call1cc(h2::rdp(self, 0x10), r1);
    if ((r & 0xFFu) != 0u) {
        const uint32_t r3 = F6030_Call660(h2::rdp(self, 0x10));
        r = F6030_Call24(h2::rdp(self, 0x10), r3);
    }
    h2::wr<uint8_t>(self, 0x2C, 1);
    return r;
}

} // namespace h2::impl
