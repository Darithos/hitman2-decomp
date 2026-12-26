// ZHITMAN2 vtable slot 366 -- 0x0051FA00 -- run the base update 0x0045F2D0, then (when the object at sys->0x170C gives an entity that accepts the 0x400424 query and has a child object at +0x192) copy the matrix a1, ask
// the child for a transform and hand it to the entity; finally, when the byte at this->0xC9B is set, run three update helpers.
//
//   uint32_t __thiscall ZHITMAN2_vf366(ZHITMAN2* this, const float* a1 /*36-byte matrix*/, const void* a2);     // RET 8; EAX: see below
//
// uint32_t frame[21];                                        // `sub esp,0x54`, all contiguous: [0..2] Y (12 bytes), [3..11] X (36 bytes, a matrix), [12..20] Z (36 bytes)
// r1 = 0x0045F2D0(this, a1, a2);                             // __thiscall, RET 8 (ZPlayer_vf366)
// r2 = ([0x006A8C64])->0x170C .vf33(0);                      // vtable +0x84, RET 4, EAX at the call = r1
// e  = 0x00424330(([0x006A8C64])->0x98, r2);                 // GeomRefToPtr, RET 4, full EAX; sys is RE-READ; e is used UNCHECKED
// r4 = e.vf115(0x400424);                                    // vtable +0x1CC, RET 4, EAX at the call = e; AL tested
// if (AL(r4) != 0) {                                         //   else EAX = r4
//     c = e->0x192;  if (c != 0) {                           //   else EAX = 0
//         0x005C2080(ECX = &X, EDX = a1)                     // copies 36 bytes a1 -> X (rep movsd x9), plain RET (leaves EAX alone; the value is dead: overwritten right after)
//         c = e->0x192;  (re-read)  r5 = c.vf39(&Z, &Y, &X); // vtable +0x9C, RET 12 (first stack arg = &Z, then &Y, then &X), EAX at the call = c's vtable pointer; AL tested
//         if (AL(r5) != 0) r6 = e.vf32(&Z, &Y);              // vtable +0x80, RET 8, EAX at the call = e's vtable pointer; EAX = r6
//         else EAX = r5;
//     } }
// if (this->0xC9B == 0) return EAX & 0xFFFFFF00;             // `mov al,[edi+0xc9b]; test al,al; jz ret`: only AL is written, so bits 8..31 are whatever EAX was (the last result above)
// 0x0051CCA0(this); 0x0051E040(this); return 0x0051C470(this);   // each __thiscall, no stack args, plain RET; the result is the one of the last call
//
// EAX AT THE RET: either the last virtual result (or r4 / r5 / 0 on the early exits) with AL replaced by the byte (always 0 on this exit => the low byte is 0), or the result of 0x0051C470 (a plain call is exact:
// 0x0051E040 and 0x0051C470 write the full EAX on every path (tools/audit_callee_eax.py says not leaky); 0x0051CCA0 can leave EAX alone but its value is overwritten by 0x0051E040 before it matters).
// Callee-EAX: the four virtual calls (vf33 on the sys object, vf115 / vf32 on e, vf39 on c) go to classes loaded through pointers and may return without writing EAX, which hands back the EAX the original had
// at the call (r1 / e / the vtable pointers): they go through naked preload thunks (ECX, EAX and the stack arguments like the original) and the value `eax` is tracked across the control flow; the lab mocks are naked
// pass-throughs that sometimes return their entry EAX unchanged.
// R2: the local frame is 0x54 bytes (Y 12 + X 36 + Z 36, contiguous); the mock of vf39 writes all of Z and Y, the mock of 0x005C2080 copies all of X.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZHITMAN2_vf366.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a_n..a_1 ; call fn   -- a __thiscall virtual method (RET 4*n) that may return without writing EAX; a1 is the first C argument (pushed last)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf366_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf366_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf366_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]       // a3
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* ptr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
// the method in slot `slot` of the vtable that `vt` points at
inline uintptr_t slotOf(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(ptr(vt), slot * 4u); }
}

uint32_t __fastcall ZHITMAN2_vf366(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t frame[21];                                          // 0x54 bytes: Y[0..2], X[3..11], Z[12..20]
    uint32_t* const Y = &frame[0];
    uint32_t* const X = &frame[3];
    uint32_t* const Z = &frame[12];
    const uint32_t r1 = h2::callThis<uint32_t>(0x0045F2D0, self, a1, a2);
    const void* const obj170c = h2::rdp(h2::gp(0x006A8C64), 0x170C);
    const uint32_t vt33 = h2::rd<uint32_t>(obj170c, 0);
    const uint32_t r2 = ZHITMAN2_vf366_CallEax1(slotOf(vt33, 33), u32(obj170c), r1, 0u);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t e = h2::callThis<uint32_t>(0x00424330, helper, r2);
    const uint32_t vtE = h2::rd<uint32_t>(ptr(e), 0);
    uint32_t eax = ZHITMAN2_vf366_CallEax1(slotOf(vtE, 115), e, e, 0x00400424u);
    if ((eax & 0xFFu) != 0u) {
        if (h2::rd<uint32_t>(ptr(e), 0x192) == 0u) {
            eax = 0u;
        } else {
            reinterpret_cast<uint32_t(__fastcall*)(void*, const void*)>(h2::resolveCall(0x005C2080))(X, ptr(a1));
            const uint32_t c = h2::rd<uint32_t>(ptr(e), 0x192);
            const uint32_t vtC = h2::rd<uint32_t>(ptr(c), 0);
            eax = ZHITMAN2_vf366_CallEax3(slotOf(vtC, 39), c, vtC, u32(Z), u32(Y), u32(X));
            if ((eax & 0xFFu) != 0u) {
                const uint32_t vtE2 = h2::rd<uint32_t>(ptr(e), 0);
                eax = ZHITMAN2_vf366_CallEax2(slotOf(vtE2, 32), e, vtE2, u32(Z), u32(Y));
            }
        }
    }
    if (h2::rd<uint8_t>(self, 0xC9B) == 0u) return eax & 0xFFFFFF00u;
    h2::callThis<uint32_t>(0x0051CCA0, self);
    h2::callThis<uint32_t>(0x0051E040, self);
    return h2::callThis<uint32_t>(0x0051C470, self);
}

} // namespace h2::impl
