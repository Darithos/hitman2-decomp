// ZMoveOnSpline::vf179 -- 0x00592BB0 -- forward the two arguments to vf0 of the object at this->0x5C, then clear both one-shot flags.
//
//   uint32_t __thiscall ZMoveOnSpline_vf179(ZMoveOnSpline* this, uint32_t a, uint32_t b);              // RET 8; RETURNS (vf0 EAX & 0xFFFFFF00), callers use it
//
// r = this->0x5C.vf0(a, b);  this->0xD0 = 0;  this->0xD1 = 0;  return r & 0xFFFFFF00;
// EAX at the ret: the original does `XOR AL,AL` right after the vf0 call (to get the 0 for the two flag stores), so the low byte of the vf0 result is cleared
// and its upper three bytes are left in EAX.
//
// EAX AT THE vf0 CALL (HOOKED in the played set; fixed 2026-10-11): a slot-0 method can return without writing EAX (0x00403FE0, ZDebugGeom's, is a bare `ret`). Then the original's EAX at
// the call comes back: it is the VTABLE POINTER (`MOV EAX,[ECX]` just before `CALL [EAX]`), so the function returns (vtable pointer & 0xFFFFFF00). In the known flow the object at +0x5C is
// the one the constructor builds with 0x00596E90 (vtable 0x0065E674, slot 0 = 0x005973F0, which overwrites EAX before its RET 8), so the leak is not expected to show there -- but the
// field is not provably that object in every subclass, and a plain C++ vcall returns whatever EAX the compiler had, so the call goes through a small naked thunk
// (ZMoveOnSpline_vf179_CallVf0) that loads ECX = object, EAX = [ECX] and pushes (a, b) exactly like the original; exact whatever the object is.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf179.cpp), full EAX compared; the vf0 mock is a naked EAX pass-through that sometimes writes no / only the low byte of EAX.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push b ; push a ; call [eax]   (vtable slot 0, __thiscall, two stack arguments, RET 8; this thunk pops its own three dwords)
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf179_CallVf0(void* obj, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 12]                           // b
        push dword ptr [esp + 12]                           // a   (each push moves ESP by 4, so the next lower argument sits at the same displacement)
        mov  ecx, [esp + 12]                                // obj
        mov  eax, [ecx]
        call dword ptr [eax]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf179(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    const uint32_t r = ZMoveOnSpline_vf179_CallVf0(rdp(self, 0x5C), a, b);
    wr<uint8_t>(self, 0xD0, 0);
    wr<uint8_t>(self, 0xD1, 0);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
