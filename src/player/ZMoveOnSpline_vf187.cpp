// ZMoveOnSpline vtable slot 187 -- 0x005930D0 -- fetch two 12-byte vectors from this (vf33), resolve `ref` to an object and let it build the object this+0x16B from them; store a scaled int at this+0x173.
//
//   uint32_t __thiscall ZMoveOnSpline_vf187(ZMoveOnSpline* this, uint32_t ref, int32_t n);            // RET 8; EAX = the result of vf109 of the new object
//
// this.vf33(&v1 /*frame+0xC*/, &v0 /*frame*/);                   // vtable +0x84, 2 stack args (pushed &v0 then &v1): two out vectors inside the original's 0x30-byte frame (sub esp,0x30)
// this.vf11();                                                   // vtable +0x2C, no args, result unused
// this->0xC8 = 0;
// h = [0x006A8C64]->0x98;                                        // g_pSysInterface (global POINTER, used unchecked), read twice: here and for the +0xAD8 read below
// o = 0x00424330(h /*ECX*/, ref);                                // GeomRefToPtr, __thiscall, 1 stack arg; o is used unchecked
// vt = o->0;  k = ([0x006A8C64]->0x98)->0xAD8;
// r = vt[106](o, k, &v1, &v0, 0, 0, 0, 1);                       // vtable +0x1A8, 7 stack args (pushed 1,0,0,0,&v0,&v1,k), EAX = r (non-leaky targets)
// this->0x16B = r;                                               // unaligned dword
// r.vf12();                                                      // vtable +0x30 (the register r, not re-read)
// e = (this->0x16B).vf109();                                     // this->0x16B RE-READ, then vtable +0x1B4, no args; its result stays in EAX
// this->0x173 = (float)((double)n * [0x00647C28]);               // FILD m32 [n] ; FMUL m32 [0x647C28] ; FSTP m32 [this+0x173]: done with the real x87 instructions
// return e;
// Callee-EAX: slot 106 (r) and slot 109 have only non-leaky targets (audit), 0x00424330 writes all of EAX; the FILD/FMUL/FSTP do not touch EAX, so EAX at the RET is the vf109 result.
// The mock frame: the callees may write the whole 0x30 bytes at &v0 (R2): the buffer is 0x30 bytes.
// Global read: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/ZMoveOnSpline_vf187.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// FILD m32 [tmp] ; FMUL m32 [mulp] ; FSTP m32 [dst]
__declspec(naked) void __stdcall ZMoveOnSpline_vf187_IntMulStore(const void* tmp, const void* mulp, void* dst) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        fild dword ptr [eax]
        fmul dword ptr [edx]
        fstp dword ptr [ecx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf187(void* self, void* /*edx*/, uint32_t ref, int32_t n) {
    alignas(4) uint8_t frame[0x30];                                // sub esp,0x30
    void* const v0 = frame;
    void* const v1 = frame + 0xC;
    h2::vcall<uint32_t>(self, 33, v1, v0);
    h2::vcall<uint32_t>(self, 11);
    h2::wr<uint32_t>(self, 0xC8, 0u);
    const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, helper, ref);
    const uint32_t vt = h2::rd<uint32_t>(o, 0);
    helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t k = h2::rd<uint32_t>(helper, 0xAD8);
    void* r;
    {
        void* const* v = reinterpret_cast<void* const*>(static_cast<uintptr_t>(vt));
        r = reinterpret_cast<void*(__thiscall*)(const void*, uint32_t, const void*, const void*, uint32_t, uint32_t, uint32_t, uint32_t)>(v[106])(
            o, k, v1, v0, 0u, 0u, 0u, 1u);
    }
    h2::wr<uint32_t>(self, 0x16B, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r)));
    h2::vcall<uint32_t>(r, 12);
    void* const r2 = h2::rdp(self, 0x16B);
    const uint32_t e = h2::vcall<uint32_t>(r2, 109);
    const int32_t tmp = n;
    ZMoveOnSpline_vf187_IntMulStore(&tmp, h2::gaddr(0x00647C28), static_cast<uint8_t*>(self) + 0x173);
    return e;
}

} // namespace h2::impl
