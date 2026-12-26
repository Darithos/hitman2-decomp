// FUN_005f4040 -- 0x005F4040 -- tear down the member objects of a sound object (sound.cpp): this+0x1C (a virtual call, then its deleting destructor), this+0x20 (deleting destructor),
// this+0x14 (a COM-style Release); every field is cleared.
//
//   uint32_t __thiscall FUN_005f4040(void* this);     // plain RET, no stack argument; EAX = the Release result of this+0x14, or 0 when that field is null
//
//   a = [this+0x1C];  if (a) { a->vf16();                       // call [vtbl+0x40], thiscall, no stack argument, result ignored
//                              a = [this+0x1C] (re-read);  if (a) a->vf1(1);   // call [vtbl+4], 1 stack argument = 1 (scalar deleting destructor of the member's class)
//                              [this+0x1C] = 0; }
//   b = [this+0x20];  if (b) b->vf0(1);                          // call [vtbl+0], 1 stack argument = 1
//   d = [this+0x14];  [this+0x20] = 0;
//   r = d ? COM(d, vtbl+8)(d) : 0;  [this+0x14] = 0;  return r;  // `mov eax,[this+0x14] ; cmp eax,edi(0)` leaves EAX = 0 on the null path
//
// The Release is COM-style: ECX = the object's vtable pointer, the object is the stack argument, stdcall (RET 4 assumed from the push count). Callee-EAX rule: naked thunk entering the callee
// with EAX = the object pointer. The arities of the three other slots (member classes unknown: slot 16 / 1 / 0 of the object loaded from this+0x1C / 0x20) are taken from the pushes.
// Verified in the function lab (tests/lab/FUN_005f4040.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[esp+4] ; mov ecx,[eax] ; push eax ; call [ecx+8] ; ret 4   (EAX = object at the call, ECX = its vtable)
__declspec(naked) uint32_t __stdcall F4040_Call8(void* /*obj*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push eax
        call dword ptr [ecx + 8]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f4040(void* self, void* /*edx*/) {
    void* a = h2::rdp(self, 0x1C);
    if (a) {
        h2::vcall<void>(a, 16);                                  // vtable of the member class: slot 16 (+0x40), no argument
        a = h2::rdp(self, 0x1C);
        if (a) h2::vcall<void>(a, 1, 1u);                        // slot 1 (+4), argument 1
        h2::wr<uint32_t>(self, 0x1C, 0u);
    }
    void* b = h2::rdp(self, 0x20);
    if (b) h2::vcall<void>(b, 0, 1u);                            // slot 0, argument 1
    void* d = h2::rdp(self, 0x14);
    h2::wr<uint32_t>(self, 0x20, 0u);
    uint32_t r = 0u;
    if (d) r = F4040_Call8(d);
    h2::wr<uint32_t>(self, 0x14, 0u);
    return r;
}

} // namespace h2::impl
