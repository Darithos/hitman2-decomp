// ZEngineDataBase::SetAllocSequencePercent -- 0x00422CF0 -- map (allocation sequence step, fraction) to an overall percentage, store it when it grew, report it to the UI object.
//
//   float __thiscall SetAllocSequencePercent(ZEngineDataBase* this, int step, const char* name, float frac);    // RET 0xC; result in ST0; `name` is not used
//
// if (step == 6) return *(float*)0x0063B7F0;                     // .rdata constant (0.0): FLD m32
// t[7] = { 0, 0.2f, 0.4f, 0.8f, 0.9f, 0.95f, 1.0f };             // dword patterns 0, 3E4CCCCD, 3ECCCCCD, 3F4CCCCD, 3F666666, 3F733333, 3F800000 (a 28-byte local table)
// res = (t[step+1] - t[step]) * frac + t[step];                  // x87, in the ORIGINAL's operation order and live precision: FLD, FLD, FSUB st0,st1, FMUL m32, FADD st0,st1, FSTP m32
// if (this->0xBAF + *(float*)0x0063F56C < res) {                 // FLD m32 [unaligned], FADD m32, FCOMP m32; `test ah,5; jp skip`: taken unless exactly C0 (less) is set
//     this->0xBAF = res;                                         // raw dword store (the float bits of `res`)
//     if (res != *(float*)0x0063B7F0) {                          // FCOMP m32; `test ah,0x44; jnp skip`: taken only for EQUAL (C3); NaN (unordered) and less/greater continue
//         ui = [0x006A8C64]->0x170C;                             // g_pSysInterface (global POINTER, used unchecked) -> object, null is tested
//         if (ui) ui.vf130(res, 0xFF7F0000, 0xFF7F0000);         // vtable +0x208, __thiscall, 3 stack args (RET 0xC); result ignored
//     }
// }
// return this->0xBAF;                                            // FLD m32 (re-read)
// Out-of-range `step` (not 0..6) reads other stack words in the original (undefined; the game passes the ALLOCSEQUENCESTATUS enum 0..6): not reproduced, the table here has 7 entries.
// EAX: this is a float function, callers read ST0 only (the original leaves a scratch value in EAX: 6 on the step==6 path, the x87 status word or the vf130 result otherwise).
// The 1.0f..0.2f constants are immediates in the original (stored into a local table), the two comparands 0x0063B7F0 / 0x0063F56C are .rdata constants (real in the lab).
// Global read: 0x006A8C64 (pointer, only on the report path). Verified in the function lab (tests/lab/ZEngineDataBase_SetAllocSequencePercent.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

float __fastcall ZEngineDataBase_SetAllocSequencePercent(void* self, void* /*edx*/, int step, const char* /*name*/, uint32_t fracBits) {
    if (step == 6) return h2::g<float>(0x0063B7F0);
    const uint32_t t[7] = {0u, 0x3E4CCCCDu, 0x3ECCCCCDu, 0x3F4CCCCDu, 0x3F666666u, 0x3F733333u, 0x3F800000u};
    const uint32_t* const ti = &t[step];
    uint32_t res;
    __asm {
        mov   eax, ti
        fld   dword ptr [eax]
        fld   dword ptr [eax + 4]
        fsub  st(0), st(1)
        fmul  dword ptr [fracBits]
        fadd  st(0), st(1)
        fstp  dword ptr [res]
        fstp  st(0)
    }
    const uint32_t cur = h2::rd<uint32_t>(self, 0xBAF);
    const uint32_t kInc = h2::g<uint32_t>(0x0063F56C);
    uint32_t sw;
    __asm {
        fld   dword ptr [cur]
        fadd  dword ptr [kInc]
        fcomp dword ptr [res]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t cc = (sw >> 8) & 0x5u;                       // test ah,5 ; jp skip: parity odd (exactly one of C0 / C2) continues
    if (cc == 0x1u || cc == 0x4u) {
        h2::wr<uint32_t>(self, 0xBAF, res);
        const uint32_t kZero = h2::g<uint32_t>(0x0063B7F0);
        __asm {
            fld   dword ptr [res]
            fcomp dword ptr [kZero]
            fnstsw ax
            movzx eax, ax
            mov   sw, eax
        }
        const uint32_t cc2 = (sw >> 8) & 0x44u;                 // test ah,0x44 ; jnp skip: parity odd (exactly one of C3 / C2) skips
        if (cc2 != 0x40u && cc2 != 0x04u) {
            const void* const sys = h2::gp(0x006A8C64);
            const void* const ui = h2::rdp(sys, 0x170C);
            if (ui) h2::vcall<uint32_t>(ui, 130, res, 0xFF7F0000u, 0xFF7F0000u);
        }
    }
    return h2::rd<float>(self, 0xBAF);
}

} // namespace h2::impl
