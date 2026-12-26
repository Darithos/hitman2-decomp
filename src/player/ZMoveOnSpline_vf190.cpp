// ZMoveOnSpline vtable slot 190 -- 0x00593270 -- fetch a reference via vf176(this->0x177), remember it at this+0x17B and set two float fields of the object it names (0x50 / 0x54) from its float at +0x7C.
//
//   uint32_t __thiscall ZMoveOnSpline_vf190(ZMoveOnSpline* this);            // plain RET; EAX = the dword this+0x17B (re-read at the end)
//
// r = this.vf176(this->0x177);                                   // vtable +0x2C0, 1 stack arg; the result is stored and passed on as a full register
// this->0x17B = r;
// e = 0x004242C0(r);                                             // SRefToPtr, __stdcall, 1 stack arg (RET 4); the original first loads ECX = [0x006A8C64]->0x98 (dead: the callee ignores ECX) - not reproduced
// if (e != 0) {
//     if (e->0x7C == [0x0063B7F0]) {                             // FLD m32 ; FCOMP m32 ; FNSTSW AX ; TEST AH,0x44 ; JP: the JP is NOT taken only when the compare says "equal" (C3 = 1, C2 = 0);
//         e->0x50 = 0x3F800000 (1.0f); e->0x54 = 0x40000000 (2.0f);               // greater / less / unordered (NaN) all take the other branch
//     } else {
//         e->0x50 = 0x43480000 (200.0f);  e->0x54 = (float)(e->0x7C * [0x00644734]);       // FLD m32 [e+0x7C] ; MOV [e+0x50] ; FMUL m32 ; FSTP m32 [e+0x54]
//     }
// }
// return this->0x17B;                                            // `mov eax,[esi+0x17B]`: re-read, EAX = the full dword (no callee EAX involved)
// x87: the compare and the multiply run as the original's own FLD/FCOMP/FNSTSW and FLD/FMUL/FSTP in tiny naked helpers (precision control, sticky exception flags and signalling NaNs behave like the game).
// Callee-EAX: none (the vf176 result is stored, the final EAX is reloaded from memory). Global: 0x006A8C64 is read only by the dead `mov ecx,[edx+0x98]`; 0x004242C0 reads it itself.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf190.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// FLD m32 [obj+0x7C] ; FCOMP m32 [0x0063B7F0] ; FNSTSW AX  -> the x87 status word (ECX = obj)
__declspec(naked) uint32_t __fastcall ZMoveOnSpline_vf190_Cmp(const void* /*obj*/) {
    __asm {
        fld   dword ptr [ecx + 0x7C]
        mov   edx, 0x0063B7F0
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        ret
    }
}
// FLD m32 [obj+0x7C] ; MOV dword ptr [obj+0x50], 0x43480000 ; FMUL m32 [0x00644734] ; FSTP m32 [obj+0x54]   (ECX = obj)
__declspec(naked) void __fastcall ZMoveOnSpline_vf190_Scale(void* /*obj*/) {
    __asm {
        fld   dword ptr [ecx + 0x7C]
        mov   dword ptr [ecx + 0x50], 0x43480000
        mov   edx, 0x00644734
        fmul  dword ptr [edx]
        fstp  dword ptr [ecx + 0x54]
        ret
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf190(void* self, void* /*edx*/) {
    const uint32_t k = h2::rd<uint32_t>(self, 0x177);
    const uint32_t r = h2::vcall<uint32_t>(self, 176, k);
    h2::wr<uint32_t>(self, 0x17B, r);
    void* const e = h2::callStd<void*>(0x004242C0, r);
    if (e != nullptr) {
        const uint32_t ah = (ZMoveOnSpline_vf190_Cmp(e) >> 8) & 0xFFu;
        const uint32_t t = ah & 0x44u;                                   // TEST AH,0x44 ; JP taken when the parity of the result is even (t = 0 or 0x44)
        if (t == 0u || t == 0x44u) {
            ZMoveOnSpline_vf190_Scale(e);
        } else {
            h2::wr<uint32_t>(e, 0x50, 0x3F800000u);
            h2::wr<uint32_t>(e, 0x54, 0x40000000u);
        }
    }
    return h2::rd<uint32_t>(self, 0x17B);
}

} // namespace h2::impl
