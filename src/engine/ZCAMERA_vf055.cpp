// ZCAMERA vtable slot 55 -- 0x004307A0 -- when the camera is enabled (bit 0 of the byte at +0x14), compute a 3-float vector from the camera's tangent and pass it, with the caller's three
// arguments, to two virtual methods of the first argument.
//
//   uint32_t __thiscall ZCAMERA_vf055(ZCAMERA* this, ZObj* obj, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 16; EAX = see below
//
// if (!(byte this->0x14 & 1)) return <caller's EAX on entry>;                     (the original never writes EAX on this path: `entryEax`)
// float v[3];                                                                     (the original's 12-byte frame area `sub esp,0xc`; the callee below receives its address)
// t  = tan(this->0x58 * 0.5f)                (0x00430790(float): __stdcall RET 4, `fld [esp+4]; fptan; fstp st0; ret 4` -> ST0, an 80-bit value; the argument is the product STORED as a float)
// x  = t * 200.0f                            (FMUL float [0x00640848] on the live FPU)
// v[0] = (float)x;   v[1] = (float)(x / this->0x3c);   v[2] = 200.0f             (x87: the division uses the UNROUNDED product x, not v[0]; precision control = the live one)
// obj.vf121(a3, a4, v);                                                           (vtable slot 121 = [vtable+0x1E4], 3 stack args; result unused)
// return obj.vf120(a3, a4, a2, (this->0x14 >> 3) & 0xFFFFFF01);                   (slot 120 = [vtable+0x1E0], 4 stack args; flags re-read AFTER the vf121 call, the vtable re-read too)
//
// The whole x87 sequence (FLD / FMUL / FSTP / call / FMUL / FST / FDIV / FSTP) is one __asm block so that the precision control, signalling NaNs and the 80-bit callee result behave as in the
// original (compute-in-C++ would round differently at 53/64-bit precision control). The callee address goes through h2::resolveCall (the lab stands a mock in for 0x00430790).
//
// EAX AT THE RET: flag bit clear -> the caller's EAX (`entryEax`, the hook stub copies it into EDX for functions whose 2nd parameter is so named); flag bit set -> the result of the vf120 call.
// At that call EAX holds the pushed value `(flags >> 3) & 0xFFFFFF01`, and the virtual target is unknown, so a vf120 that returns without writing EAX would hand exactly that value back:
// the call goes through a naked preload thunk (CallVt120) that loads EAX with it first. The vf121 result never reaches EAX (overwritten by `mov eax,[edi+0x14]`).
// Verified in the function lab (tests/lab/ZCAMERA_vf055.cpp), full EAX compared, at precision control 24, 53 and 64. Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// obj.vf120(a3, a4, a2, val) with EAX = val at the call (as in the original), vtable read at call time. __stdcall(obj, a3, a4, a2, val): pops its own 20 bytes.
__declspec(naked) uint32_t __stdcall ZCAMERA_vf055_CallVt120(void* obj, uint32_t a3, uint32_t a4, uint32_t a2, uint32_t val) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x1E0]
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZCAMERA_vf055(void* self, uint32_t entryEax, void* obj, uint32_t a2, uint32_t a3, uint32_t a4) {
    if ((rd<uint8_t>(self, 0x14) & 1u) == 0u) return entryEax;
    float v[3];                                             // the original: sub esp,0xc -- exactly 12 bytes
    const uintptr_t tanFn = h2::resolveCall(0x00430790);
    __asm {
        mov   edi, self
        lea   esi, v
        mov   ebx, tanFn
        fld   dword ptr [edi + 0x58]
        mov   eax, 0x0063B864
        fmul  dword ptr [eax]
        sub   esp, 4
        fstp  dword ptr [esp]
        call  ebx                                           // __stdcall float(float) -> ST0, pops its argument
        mov   eax, 0x00640848
        fmul  dword ptr [eax]
        fst   dword ptr [esi]
        fdiv  dword ptr [edi + 0x3C]
        fstp  dword ptr [esi + 4]
    }
    v[2] = 200.0f;                                          // mov dword ptr [esp+0x24], 0x43480000
    h2::vcall<void>(obj, 121, a3, a4, static_cast<float*>(v));
    const uint32_t val = (rd<uint32_t>(self, 0x14) >> 3) & 0xFFFFFF01u;
    return ZCAMERA_vf055_CallVt120(obj, a3, a4, a2, val);
}

} // namespace h2::impl
