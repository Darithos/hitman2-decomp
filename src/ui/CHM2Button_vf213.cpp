// CHM2Button vtable slot 213 (also slot 216 of CHM2Button and slot 183 of CGfxHandlerHitman2) -- 0x00533DC0 -- walks three virtual getters, then a jump-table switch picks a dword field of the last object.
//
//   uint32_t __thiscall CHM2Button_vf213(CHM2Button* this, uint32_t a1);    // RET 4; EAX = a field of the third object, or 0xFFFF9988
//
//   o1 = this->vf0();    o2 = o1->vf170();    o3 = o2->vf203();        // `call [eax]`, `call [edx+0x2A8]`, `call [edx+0x32C]`; no stack arguments, each result is the next ECX; ALWAYS executed, even for
//                                                                       // an out-of-range a1
//   i = a1 - 1 (unsigned);  if (i > 0x1F) return 0xFFFF9988;
//   the byte table at 0x00533E4C maps i to a jump-table entry (0x00533E30, 7 dwords); read from the exe:
//       i = 0 (a1=1) -> [o3+0x80]    i = 1 (a1=2) -> [o3+0x8C]    i = 3 (a1=4) -> [o3+0x84]    i = 7 (a1=8) -> [o3+0x88]    i = 15 (a1=16) -> [o3+0x94]    i = 31 (a1=32) -> [o3+0x90]
//       every other i -> 0xFFFF9988   (the default entry)
//
// CALLEE-EAX: each call's result is dereferenced, and the original enters each call with EAX = the vtable pointer (vf0) / the receiver object (vf170, vf203). vf0 is 0x004409E0 in every class of the
// CHM2Button hierarchy (CHM2Button, CHM2ButtonCustom; statically not leaky), but vf170 and vf203 are called on objects of UNKNOWN class and some of the targets in the exe's vtables for those
// slots can return without writing EAX (0x00404C80, 0x00422470, 0x00455800, 0x00403FE0, 0x00475790, 0x005D6090 ... per tools/audit_callee_eax.py), which would hand the receiver back as the "result".
// All three calls therefore go through naked thunks that load ECX/EAX/EDX like the original (the same for vf0 although its targets are not leaky). The three results are never tested: a leaky
// target simply makes o2 == o1 (or o3 == o2), as in the original; the lab mocks do exactly that half of the time.
// Unchecked by the lab: the call targets themselves (mocked); the real 0x004409E0 is a large function (the ZGROUP bounding-box routine) of which only its EAX behaviour is assumed.
// Verified in the function lab (tests/lab/CHM2Button_vf213.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax]                          (ecx = this, EAX = its vtable pointer)
__declspec(naked) uint32_t __fastcall CHM2Button_vf213_Call0(void* /*this*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax]
        ret
    }
}
// mov edx,[eax] ; mov ecx,eax ; call [edx+0x2A8]       (EAX = ECX = the object)
__declspec(naked) uint32_t __fastcall CHM2Button_vf213_Call170(void* /*obj*/) {
    __asm {
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x2A8]
        ret
    }
}
// mov edx,[eax] ; mov ecx,eax ; call [edx+0x32C]
__declspec(naked) uint32_t __fastcall CHM2Button_vf213_Call203(void* /*obj*/) {
    __asm {
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x32C]
        ret
    }
}
} // namespace

uint32_t __fastcall CHM2Button_vf213(void* self, void* /*edx*/, uint32_t a1) {
    void* const o1 = reinterpret_cast<void*>(static_cast<uintptr_t>(CHM2Button_vf213_Call0(self)));
    void* const o2 = reinterpret_cast<void*>(static_cast<uintptr_t>(CHM2Button_vf213_Call170(o1)));
    void* const o3 = reinterpret_cast<void*>(static_cast<uintptr_t>(CHM2Button_vf213_Call203(o2)));
    const uint32_t i = a1 - 1u;
    if (i > 0x1Fu) return 0xFFFF9988u;
    switch (i) {
        case 0:  return h2::rd<uint32_t>(o3, 0x80);
        case 1:  return h2::rd<uint32_t>(o3, 0x8C);
        case 3:  return h2::rd<uint32_t>(o3, 0x84);
        case 7:  return h2::rd<uint32_t>(o3, 0x88);
        case 15: return h2::rd<uint32_t>(o3, 0x94);
        case 31: return h2::rd<uint32_t>(o3, 0x90);
        default: return 0xFFFF9988u;
    }
}

} // namespace h2::impl
