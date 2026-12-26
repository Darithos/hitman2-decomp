// ZUSERLIGHT vtable slot 0 -- 0x00443BC0 -- push the user light's data into the light object at this+8 (a position vector and a radius); x87 code.
//
//   uint32_t __thiscall ZUSERLIGHT_vf000(ZUSERLIGHT* this);     // plain RET; EAX = this+8 when the object has no +0x68 value, else the result of the last call (0x005BA9B0)
//
// obj = *(void**)(this + 8)
// if (*(uint32_t*)(obj + 0x68) == 0) return obj;                                  (`mov eax,[esi+8] ; mov ecx,[eax+0x68] ; test ecx,ecx ; jz` -> EAX = obj)
// f = *(float*)(this + 0x30);   B = (f, f, f);  A = (-f, -f, -f);                  (4 x `fld [esi+0x30]`; the stores are FSTP/FST m32 round trips)
// C = B + A                                                                         (per component: fld B_i ; fadd A_i ; the three results are stored after the three adds)
// callThis(0x005C1EF0, &C, 0.5f)       -- `push 0x3f000000`: scale the 3 floats at C by 0.5 (the real callee does FLD arg ; FMUL [ecx] ; FSTP [ecx])
// callThis(0x005BBD00, *(this+8), &C)  -- copies the 3 floats of C into obj+0x30.. and sets bit 0x100000 in obj+0x3C
// C = B - C                                                                         (per component: fld B_i ; fsub C_i; the three results are stored after the three subs)
// len = (float)( sqrt( C2*C2 + C1*C1 + C0*C0 ) + *(float*)0x0063B7E8 )              (x87: no rounding between the steps except the live precision control; stored as a float)
// callThis(0x005BBCC0, *(this+8), len) -- stores the float at obj+0x4C, sets bit 0x100000
// return callThis(0x005BA9B0, *(this+8), &C)  -- copies C into obj+0x40.., clamps each tiny component to 2^-13 (0x39000000), sets bit 0x100000; EAX = obj[0x3C] | 0x100000
//
// `*(this+8)` is re-read before EVERY call (the original does `mov ecx,[esi+8]` each time).
// FRAME (R2): the original reserves `sub esp,0x30`: [0x00..0x0B] pointer spills, C = +0x0C (12 bytes), B = +0x18, A = +0x24. C has exactly 12 bytes of room (B follows), so the
// buffer here is the whole 0x30-byte frame with the same offsets: whatever a callee writes past C lands in B exactly as in the original.
// EAX AT THE RET: the last call's result. 0x005BA9B0 writes EAX completely on its only path (`mov eax,[esp+4]` first, `mov eax,[ecx+0x3c]` before the ret), so the result does not depend
// on the EAX at its entry (the 0x005BBCC0 result: `mov eax,[esp+4]`, also a full write) and a plain call result is the original's EAX (no entryEax / thunk needed).
// x87: every float sequence is the original's own FLD / FADD / FSUB / FMUL / FADDP / FSQRT / FSTP in an __asm block, so rounding (the live precision control: 24-bit in the game's main
// thread), NaN payloads and signalling-NaN quieting are those of the original FPU code.
// Verified in the function lab (tests/lab/ZUSERLIGHT_vf000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// B = (f, f, f), A = (-f, -f, -f) where f = *src (four separate `fld [src]` loads, as in the original).
__declspec(noinline) void ZUSERLIGHT_vf000_Fill(const void* src, float* B, float* A) {
    __asm {
        mov  eax, src
        mov  edx, B
        mov  ecx, A
        fld  dword ptr [eax]
        fstp dword ptr [edx]
        fld  dword ptr [eax]
        fstp dword ptr [edx + 4]
        fld  dword ptr [eax]
        fstp dword ptr [edx + 8]
        fld  dword ptr [eax]
        fchs
        fst  dword ptr [ecx]
        fst  dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
// C = B + A
__declspec(noinline) void ZUSERLIGHT_vf000_Add(const float* B, const float* A, float* C) {
    __asm {
        mov   edx, B
        mov   eax, A
        mov   ecx, C
        fld   dword ptr [edx]
        fadd  dword ptr [eax]
        fld   dword ptr [edx + 4]
        fadd  dword ptr [eax + 4]
        fld   dword ptr [edx + 8]
        fadd  dword ptr [eax + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
    }
}
// C = B - C
__declspec(noinline) void ZUSERLIGHT_vf000_Sub(const float* B, float* C) {
    __asm {
        mov   edx, B
        mov   eax, C
        mov   ecx, C
        fld   dword ptr [edx]
        fsub  dword ptr [eax]
        fld   dword ptr [edx + 4]
        fsub  dword ptr [eax + 4]
        fld   dword ptr [edx + 8]
        fsub  dword ptr [eax + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
    }
}
// *dstBits = bits of (float)(sqrt(C2*C2 + C1*C1 + C0*C0) + *(float*)0x0063B7E8)
__declspec(noinline) void ZUSERLIGHT_vf000_Len(const float* C, uint32_t* dstBits) {
    __asm {
        mov   eax, C
        mov   edx, dstBits
        fld   dword ptr [eax + 8]
        fmul  dword ptr [eax + 8]
        fld   dword ptr [eax + 4]
        fmul  dword ptr [eax + 4]
        faddp st(1), st
        fld   dword ptr [eax]
        fmul  dword ptr [eax]
        faddp st(1), st
        fsqrt
        fadd  dword ptr ds:[0x0063B7E8]
        fstp  dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall ZUSERLIGHT_vf000(void* self, void* /*edx*/) {
    void* const obj = rdp(self, 8);
    if (rd<uint32_t>(obj, 0x68) == 0u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));

    alignas(4) uint8_t frame[0x30];                                    // the original's `sub esp,0x30` frame: C at +0x0C, B at +0x18, A at +0x24
    float* const C = reinterpret_cast<float*>(frame + 0x0C);
    float* const B = reinterpret_cast<float*>(frame + 0x18);
    float* const A = reinterpret_cast<float*>(frame + 0x24);

    ZUSERLIGHT_vf000_Fill(static_cast<const uint8_t*>(self) + 0x30, B, A);
    ZUSERLIGHT_vf000_Add(B, A, C);
    h2::callThis<uint32_t>(0x005C1EF0, C, 0x3F000000u);
    h2::callThis<uint32_t>(0x005BBD00, rdp(self, 8), C);
    ZUSERLIGHT_vf000_Sub(B, C);
    uint32_t lenBits;
    ZUSERLIGHT_vf000_Len(C, &lenBits);
    h2::callThis<uint32_t>(0x005BBCC0, rdp(self, 8), lenBits);
    return h2::callThis<uint32_t>(0x005BA9B0, rdp(self, 8), C);
}

} // namespace h2::impl
