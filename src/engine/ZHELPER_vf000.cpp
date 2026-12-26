// ZHELPER vtable slot 0 -- 0x00441E70 -- build the helper's local bounding box (min/max corners from the shape flags at this->0x18) and feed centre, half-extent and radius to the owner object (this->0x8).
//
//   uint32_t __thiscall ZHELPER_vf000(ZHELPER* this);       // plain RET; EAX = the result of the LAST call, 0x005BBCC0(owner, float radius)
//
// owner = this->0x8;  0x005BBCE0(owner, 0, 0, 0);                              // RET 0xC
// min = (+1e38f ...), max = (-1e38f ...);                                      // 0x7E967699 / 0xFE967699 per component
// if (flags & 0x11) { A = (70,70,70); B = (-70,-70,-70); max = min(max, A) [0x5C25D0]; min = max(min, B) [0x5C2610]; }      // (register-argument vector helpers, see CallEcxEdx)
// if (flags & 0x02) { A = this->0x1C[3]; B = -A [0x5C1F30]; max = min(max, A);  min = max(min, B); }
// if (flags & 0x08) { A = this->0x28[3]; B = -A [0x5C1F30]; max = min(max, A);  min = max(min, B); }
// if (flags & 0x04) { min = (-0.1f, -0.1f, (float)(-this->0x34 * K)); max = (0.1f, 0.1f, (float)(this->0x34 * K)); }       // K = double at 0x0063FCA8
// R = max + min;  0x5C1EF0(R, 0.5f);  0x5BBD00(owner, R);                      // R = centre
// R = R - min;    0x5BA9B0(owner, R);                                          // R = half extent
// 0x5BBCC0(owner, (float)(sqrt(R2*R2 + R1*R1 + R0*R0) + [0x0063B7E8]));        // RET 4; EAX of the whole function = its result
// The x87 parts are executed as the original's FLD/FADD/FSUB/FMUL/FSQRT/FSTP sequences in __asm blocks (precision control and rounding of the live FPU are the original's).
// Frame: the original's `sub esp,0x48` local area is F[18] (0x48 bytes); the callees get pointers into it.
// Callee-EAX: 0x005BBCC0 is `mov eax,[esp+4]; mov [ecx+0x4c],eax; or [ecx+0x3c],0x100000; ret 4`: it writes the whole EAX (its argument), so a plain call keeps the result.
// 0x005C25D0 / 0x005C2610 / 0x005C1F30 / 0x005C1EF0 are leaf float helpers called for real (also in the lab).
// Verified in the function lab (tests/lab/ZHELPER_vf000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall-like helpers that take their second pointer in EDX: ECX = a, EDX = b (EAX is clobbered).
__declspec(naked) void __stdcall ZHELPER_vf000_CallEcxEdx(uintptr_t /*fn*/, void* /*ecxv*/, void* /*edxv*/) {
    __asm {
        mov eax, [esp + 4]
        mov ecx, [esp + 8]
        mov edx, [esp + 12]
        call eax
        ret 12
    }
}
} // namespace

uint32_t __fastcall ZHELPER_vf000(void* self, void* /*edx*/) {
    uint32_t F[18];                                                  // F[3..5] = A (esp+0x14), F[6..8] = min (0x20), F[9..11] = R (0x2C), F[12..14] = max (0x38), F[15..17] = B (0x44)
    uint32_t bits;
    h2::callThis<uint32_t>(0x005BBCE0, h2::rdp(self, 8), 0u, 0u, 0u);
    const bool f11 = (h2::rd<uint8_t>(self, 0x18) & 0x11) != 0;
    F[6] = F[7] = F[8] = 0x7E967699u;
    F[12] = F[13] = F[14] = 0xFE967699u;
    if (f11) {
        F[3] = F[4] = F[5] = 0x428C0000u;
        F[15] = F[16] = F[17] = 0xC28C0000u;
        ZHELPER_vf000_CallEcxEdx(0x005C25D0, &F[12], &F[3]);
        ZHELPER_vf000_CallEcxEdx(0x005C2610, &F[6], &F[15]);
    }
    if (h2::rd<uint8_t>(self, 0x18) & 0x02) {
        F[3] = h2::rd<uint32_t>(self, 0x1C);
        F[4] = h2::rd<uint32_t>(self, 0x20);
        F[5] = h2::rd<uint32_t>(self, 0x24);
        ZHELPER_vf000_CallEcxEdx(0x005C1F30, &F[15], static_cast<uint8_t*>(self) + 0x1C);
        ZHELPER_vf000_CallEcxEdx(0x005C25D0, &F[12], &F[3]);
        ZHELPER_vf000_CallEcxEdx(0x005C2610, &F[6], &F[15]);
    }
    if (h2::rd<uint8_t>(self, 0x18) & 0x08) {
        F[3] = h2::rd<uint32_t>(self, 0x28);
        F[5] = h2::rd<uint32_t>(self, 0x30);
        F[4] = h2::rd<uint32_t>(self, 0x2C);
        ZHELPER_vf000_CallEcxEdx(0x005C1F30, &F[15], static_cast<uint8_t*>(self) + 0x28);
        ZHELPER_vf000_CallEcxEdx(0x005C25D0, &F[12], &F[3]);
        ZHELPER_vf000_CallEcxEdx(0x005C2610, &F[6], &F[15]);
    }
    if (h2::rd<uint8_t>(self, 0x18) & 0x04) {
        uint8_t* const thisb = static_cast<uint8_t*>(self);
        uint32_t* const f = F;
        F[6] = 0xBDCCCCCDu;
        F[7] = 0xBDCCCCCDu;
        F[12] = 0x3DCCCCCDu;
        F[13] = 0x3DCCCCCDu;
        __asm {
            mov  ebx, thisb
            mov  esi, f
            fld  dword ptr [ebx + 0x34]
            fchs
            fmul qword ptr ds:[0x0063FCA8]
            fstp dword ptr [esi + 32]                                // F[8]  = [esp+0x28]
            fld  dword ptr [ebx + 0x34]
            fmul qword ptr ds:[0x0063FCA8]
            fstp dword ptr [esi + 56]                                // F[14] = [esp+0x40]
        }
    }
    {
        uint32_t* const f = F;
        __asm {
            mov  esi, f
            lea  edx, [esi + 48]                                     // max
            lea  ebx, [esi + 24]                                     // min
            lea  ecx, [esi + 36]                                     // R
            fld  dword ptr [edx]
            fadd dword ptr [ebx]
            fld  dword ptr [edx + 4]
            fadd dword ptr [ebx + 4]
            fld  dword ptr [edx + 8]
            fadd dword ptr [ebx + 8]
            fxch st(2)
            fstp dword ptr [ecx]
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
        }
    }
    h2::callThis<uint32_t>(0x005C1EF0, &F[9], 0x3F000000u);
    h2::callThis<uint32_t>(0x005BBD00, h2::rdp(self, 8), &F[9]);
    {
        uint32_t* const f = F;
        __asm {
            mov  esi, f
            lea  ecx, [esi + 36]                                     // R
            lea  edx, [esi + 24]                                     // min
            fld  dword ptr [ecx]
            fsub dword ptr [edx]
            fld  dword ptr [ecx + 4]
            fsub dword ptr [edx + 4]
            fld  dword ptr [ecx + 8]
            fsub dword ptr [edx + 8]
            fxch st(2)
            fstp dword ptr [ecx]
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
        }
    }
    h2::callThis<uint32_t>(0x005BA9B0, h2::rdp(self, 8), &F[9]);
    {
        uint32_t* const f = F;
        uint32_t* const bitsPtr = &bits;
        __asm {
            mov  esi, f
            mov  edx, bitsPtr
            fld  dword ptr [esi + 44]                                // R[2]
            fmul dword ptr [esi + 44]
            fld  dword ptr [esi + 40]                                // R[1]
            fmul dword ptr [esi + 40]
            faddp st(1), st
            fld  dword ptr [esi + 36]                                // R[0]
            fmul dword ptr [esi + 36]
            faddp st(1), st
            fsqrt
            fadd dword ptr ds:[0x0063B7E8]
            fstp dword ptr [edx]
        }
    }
    return h2::callThis<uint32_t>(0x005BBCC0, h2::rdp(self, 8), bits);
}

} // namespace h2::impl
