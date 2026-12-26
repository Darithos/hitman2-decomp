// ZSlider::vf193 -- 0x004C3470 -- convert a float through the slider's scale into a step (vf210), keep the remainder in this->0xE4, then run the helper at 0x00486160.
//
//   uint32_t __thiscall ZSlider_vf193(ZSlider* this, const float* p);                                  // RET 4; RETURNS EAX (callers read it): see below
//
// f = (float)((*p - this->0xE4) / this->0xB8);  t = this->0xB4 (raw dword, kept);  r = this.vf210(f);
// this->0xE4 = (float)(this->0xE4 - ((float)t - this->0xB4) * this->0xB8);                              // E4, B4 and B8 are re-read after the call
// 0x00486160(this, p)  [original code: XOR AL,AL; RET 4];
//
// EAX AT THE CALLS (review fix 2026-10-11): the original loads EAX = the raw dword t = [this+0xB4] (`mov eax,[esi+0xb4]`, spilled to the stack with `mov [esp+0xc],eax`) and does not touch EAX
// again before `call [edx+0x348]`, so slot 210 is ENTERED WITH EAX = t. ZSlider/CHM2Slider's slot 210 is 0x004C3590, which can return without writing EAX completely: its `x == 0` exit is
// `fnstsw ax ... ret 4`, i.e. only AX (the live x87 status word) is written and bits 16..31 of the result are t's. (Its other exit is `mov eax,[ecx]` + `jmp [eax+0x34c]`, a tail call.) A C++ call
// cannot choose EAX, so slot 210 is called through a small naked thunk (ZSlider_vf193_CallVf210) that reads the vtable and loads ECX, EAX = t and the float argument exactly like the original.
// The status word itself comes from the callee's own FCOMP, run by the real method in both versions at the same x87 stack depth (empty at the call, as in the original).
// The last instruction before the RET is the call of the helper, which only writes AL (XOR AL,AL) and so hands back the EAX it was entered with: the result of the vf210 call (nothing between
// the two calls writes EAX; the x87 code does not read the status word). Result = (r & 0xFFFFFF00) | AL(helper), computed by reasoning (the helper is `XOR AL,AL; RET 4`).
// (x87: every step is rounded to double precision, only the stores round to float -- same as the lab's 53-bit control word.)
// Verified in the function lab (tests/lab/ZSlider_vf193.cpp), full EAX compared; the slot-210 mock is a naked pass-through that logs the EAX it is entered with and sometimes returns without
// writing EAX / writes only AL / writes only AX (like fnstsw ax) / writes all of it. Not hooked into the game.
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
// push f ; mov ecx, self ; mov eax, eaxIn ; mov edx, [ecx] ; call [edx + 0x348]   (vtable slot 210, one 4-byte stack argument that the callee pops; returns whatever EAX the callee leaves)
__declspec(naked) uint32_t __stdcall ZSlider_vf193_CallVf210(void* self, uint32_t eaxIn, float f) {
    __asm {
        push dword ptr [esp + 12]       // f (raw 4 bytes)
        mov  ecx, [esp + 8]             // self
        mov  eax, [esp + 12]            // eaxIn
        mov  edx, [ecx]
        call dword ptr [edx + 0x348]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZSlider_vf193(void* self, void* /*edx*/, const void* p) {
    const double x = static_cast<double>(rd<float>(p, 0));
    const double e4 = static_cast<double>(rd<float>(self, 0xE4));
    const uint32_t tBits = rd<uint32_t>(self, 0xB4);
    const double b8 = static_cast<double>(rd<float>(self, 0xB8));
    const float f = static_cast<float>((x - e4) / b8);
    const uint32_t r210 = ZSlider_vf193_CallVf210(self, tBits, f);              // EAX at the call = t (the raw dword read above)
    float t;
    memcpy(&t, &tBits, 4);
    const double d = static_cast<double>(t) - static_cast<double>(rd<float>(self, 0xB4));
    const double r = static_cast<double>(rd<float>(self, 0xE4)) - d * static_cast<double>(rd<float>(self, 0xB8));
    wr<float>(self, 0xE4, static_cast<float>(r));
    const uint32_t helper = h2::callThis<uint32_t>(0x00486160u, self, p);      // writes AL only: the upper bytes of EAX stay r210's
    return (r210 & 0xFFFFFF00u) | (helper & 0xFFu);
}

} // namespace h2::impl
