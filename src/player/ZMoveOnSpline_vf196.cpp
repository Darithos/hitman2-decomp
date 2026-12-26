// ZMoveOnSpline vtable slot 196 -- 0x00593410 -- for the two references at this+0x17B and this+0x183: resolve each to an object and set its two dwords 0x58 / 0x5C from a scaled float of the object at this+0x5C.
//
//   uint32_t __thiscall ZMoveOnSpline_vf196(ZMoveOnSpline* this);            // plain RET; EAX = see below
//
// ref = this->0x17B;
// if (ref != 0) {
//     e = 0x004242C0(ref);                                       // SRefToPtr, __stdcall, 1 stack arg (the original first loads ECX = [0x006A8C64]->0x98, a dead read: the callee ignores ECX)
//     if (e != 0) {
//         n = __ftol(this->0x5C->0x24 * (float)this->0x18B);     // FLD m32 [ecx+0x24] ; FMUL m32 [this+0x18B] ; CALL 0x005A145C (the real __ftol: truncating FISTP, EAX = low dword)
//         sum = n + this->0x187;  cur = e->0x5C;
//         e->0x58 = sum - cur;  e->0x5C = sum;                   // in this order
//     }
// }
// ref = this->0x183;
// if (ref == 0) return 0;                                        // EAX = ref = 0
// e = 0x004242C0(ref);  if (e == 0) return 0;                    // EAX = e = 0
// n = __ftol(this->0x5C->0x24 * (float)this->0x193);             // same sequence with this+0x193 and this+0x18F
// sum = n + this->0x18F;  cur = e->0x5C;  e->0x58 = sum - cur;  e->0x5C = sum;
// return sum;                                                    // EAX = sum (the last `add eax,edx`)
// x87: FLD/FMUL and the real __ftol are executed in a small naked helper exactly as the original does (live precision control / rounding, signalling NaNs, the 64-bit result's low dword).
// Callee-EAX: the returned EAX is computed here (the __ftol result plus a field); 0x004242C0 results are only tested / used as pointers.
// Global: 0x006A8C64 is read only by the dead `mov ecx,[eax+0x98]`; 0x004242C0 reads it itself. Verified in the function lab (tests/lab/ZMoveOnSpline_vf196.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// n = __ftol( [obj+0x24] * [mulp] ):  FLD m32 [obj+0x24] ; FMUL m32 [mulp] ; CALL fnFtol   (EAX = low dword of the truncated value)
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf196_MulFtol(const void* obj, const void* mulp, uintptr_t fnFtol) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        fld  dword ptr [ecx + 0x24]
        fmul dword ptr [edx]
        mov  eax, [esp + 12]
        call eax
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf196(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    const uint32_t ref1 = h2::rd<uint32_t>(self, 0x17B);
    if (ref1 != 0u) {
        void* const e = h2::callStd<void*>(0x004242C0, ref1);
        if (e != nullptr) {
            const void* const obj = h2::rdp(self, 0x5C);
            const uint32_t n = ZMoveOnSpline_vf196_MulFtol(obj, s + 0x18B, h2::resolveCall(0x005A145C));
            const uint32_t add = h2::rd<uint32_t>(self, 0x187);
            const uint32_t cur = h2::rd<uint32_t>(e, 0x5C);
            const uint32_t sum = n + add;
            h2::wr<uint32_t>(e, 0x58, sum - cur);
            h2::wr<uint32_t>(e, 0x5C, sum);
        }
    }
    const uint32_t ref2 = h2::rd<uint32_t>(self, 0x183);
    if (ref2 == 0u) return 0u;
    void* const e2 = h2::callStd<void*>(0x004242C0, ref2);
    if (e2 == nullptr) return 0u;
    const void* const obj2 = h2::rdp(self, 0x5C);
    const uint32_t n2 = ZMoveOnSpline_vf196_MulFtol(obj2, s + 0x193, h2::resolveCall(0x005A145C));
    const uint32_t add2 = h2::rd<uint32_t>(self, 0x18F);
    const uint32_t cur2 = h2::rd<uint32_t>(e2, 0x5C);
    const uint32_t sum2 = n2 + add2;
    h2::wr<uint32_t>(e2, 0x58, sum2 - cur2);
    h2::wr<uint32_t>(e2, 0x5C, sum2);
    return sum2;
}

} // namespace h2::impl
