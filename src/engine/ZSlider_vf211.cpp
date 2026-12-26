// ZSlider vtable slot 211 -- 0x004C3650 -- recompute the slider's integer position from its fields; if it differs from the geometry's current value, store it there and notify.
//
//   uint32_t __thiscall ZSlider_vf211(ZSlider* this, bool notify);            // RET 4 (only the LOW BYTE of the stack argument is tested); EAX depends on the path, see below
//
// R = 0x00424330([0x006A8C64]->0x98, this->0xC0);            // GeomRefToPtr (__thiscall, 1 stack arg, RET 4); the dword at +0xC0 is read BEFORE the global; pointer global read UNCHECKED, once
// if (R == 0) return 0;                                      // EAX = R = 0
// v = __ftol( (double)this->0xB8f * this->0xB4f - (int)this->0xBC );        // FLD m32 ; FMUL m32 ; FISUB m32 ; CALL 0x005A145C (value in ST0, plain RET, EAX = low dword of the truncated integer)
// loc[0] = v;   0x005BCC70(R->8 /*ECX*/, &loc[1]);           // __thiscall, 1 stack arg, RET 4: copies Q[0x24], Q[0x28], Q[0x2C] into loc[1..3] (a 16-byte frame, 12 bytes written)
// FILD loc[0] ; FLD (float)loc[1] ; FCOMP ; FNSTSW AX ; test ah,0x44 ; jnp skip     // skip (loc1 > v, or unordered) when C3 and C2 are both clear / both set
// skip:      return (r5BCC70 & 0xFFFF0000) | x87 status word;   // AX written by FNSTSW, bits 16..31 = the upper half of EAX = the result of 0x005BCC70 (which returns its argument, `mov eax,[esp+4]`:
//            the ADDRESS of loc[1], a stack address; taking the real call's EAX reproduces it whatever the callee leaves)
// else:      loc[1] = (float)v (FSTP m32);  r29 = R.vf29(&loc[1]);                   // slot 0x74/4, EAX at the call = R's vtable pointer (`mov eax,[edi]`): naked thunk
//            if ((uint8_t)notify == 0) return r29 & 0xFFFFFF00;                      // `mov al,[arg]` leaves bits 8..31 of the vf29 result
//            return 0x004C36E0(this);                                                // plain call, the result stays in EAX (that function writes all of EAX: it ends in a window vcall whose
//                                                                                    // ZWINDOWS callee overwrites EAX first, and its own EAX at entry is ignored: `mov eax,[esi]` first)
//
// Global read: 0x006A8C64 (pointer, one read). The FPU part runs in __asm in the original's order (precision control of the live FPU matters for the product/difference and the status word).
// Verified in the function lab (tests/lab/ZSlider_vf211.cpp), EAX compared in all 32 bits. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [obj] ; push a1 ; call [eax + slot*4]    (ONE stack argument; EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZSlider_vf211_VCallVt1(void* obj, uint32_t slot, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [eax + edx * 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZSlider_vf211(void* self, void* /*edx*/, uint32_t notify) {
    const uint32_t c0 = rd<uint32_t>(self, 0xC0);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, helper, c0)));
    if (r == nullptr) return 0u;
    const void* const selfp = self;
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    int32_t v;
    __asm {
        mov  ecx, selfp
        fld  dword ptr [ecx + 0xB8]
        fmul dword ptr [ecx + 0xB4]
        fisub dword ptr [ecx + 0xBC]
        mov  eax, ftol
        call eax
        mov  v, eax
    }
    uint32_t loc[4];
    loc[0] = static_cast<uint32_t>(v);
    const uint32_t eaxAfter = h2::callThis<uint32_t>(0x005BCC70, rdp(r, 8), &loc[1]);      // EAX stays untouched until FNSTSW AX: bits 16..31 of the result
    uint32_t sw = 0;
    uint32_t skip = 0;
    __asm {
        fild  dword ptr loc
        fld   dword ptr loc[4]
        fcomp
        fnstsw ax
        movzx ecx, ax
        mov   sw, ecx
        test  ah, 0x44
        jnp   skipped
        fstp  dword ptr loc[4]
        jmp   done
    skipped:
        fstp  st(0)
        mov   skip, 1
    done:
    }
    if (skip != 0u) return (eaxAfter & 0xFFFF0000u) | (sw & 0xFFFFu);
    const uint32_t r29 = ZSlider_vf211_VCallVt1(r, 29, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&loc[1])));
    if ((notify & 0xFFu) == 0u) return r29 & 0xFFFFFF00u;
    return h2::callThis<uint32_t>(0x004C36E0, self);
}

} // namespace h2::impl
