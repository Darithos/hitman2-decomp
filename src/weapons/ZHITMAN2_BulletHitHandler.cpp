// ZHITMAN2::BulletHitHandler -- 0x0051AA50 -- handle a bullet hit record: unless this is flagged (this->0x440 & 0x40000) or a scene variable says "ignore", look up the shooter and the victim entities of the record,
// pass the distance between them to the victim's helper object and finish with the hit reaction 0x0051ABE0.
//
//   uint32_t __thiscall ZHITMAN2_BulletHitHandler(ZHITMAN2* this, const HitRecord* hit);        // RET 4; EAX: see below (entryEax)
//
// if (this->0x440 & 0x40000) return entryEax;                                  // EAX never written on this path
// com = 0x00422270(([0x006A8C64])->0x98);                                       // GetSceneCom: lea eax,[ecx+0x1C4B]; sys = g_pSysInterface (global POINTER, read unchecked, three reads in all)
// int v = 0;  r34 = com.vf34(0x0068CA18 /*address of a global string*/, &v);    // vtable +0x88, RET 8, EAX at the call = com; v is the original's 1st local slot (the callee writes 4 bytes)
// if (v == 1 && this->0xD45 != 0) return (r34 & 0xFFFFFF00) | this->0xD45;      // `mov al,[esi+0xd45]; test al,al; jnz end`: only AL written after the vf34 call
// e1 = 0x00424330(([0x006A8C64])->0x98, hit->0xC);  if (e1 == 0) return 0;      // GeomRefToPtr: RET 4, full EAX
// if (e1 == this) return e1;                                                    // EAX = e1 (= this)
// e2 = 0x00424330(([0x006A8C64])->0x98, hit->0x8);  if (e2 == 0) return 0;      // sys re-read before each lookup
// h = e2.vf203();                                                               // vtable +0x32C, no args, EAX at the call = e2's vtable pointer; the result is TESTED and used as a receiver: preload thunk
// if (h == 0) return 0;
// float A[3] = {0,0,0}, B[3] = {0,0,0};   int v;                                // the frame: v (4), B (12), A (12), contiguous in this order (`sub esp,0x1c`)
// e1.vf34(&A);  this.vf34(&B);                                                  // vtable +0x88, RET 4 each (out vec3), results unused
// v = bits(float)  0x005C1E00(ECX = &A, EDX = &B);                              // a distance: __fastcall-style, plain RET, float in ST0, stored with FSTP (rounded to float)
// n = __ftol(h.vf207(e2, v));                                                   // vtable +0x33C, RET 8 (the float v passed as its raw 32 bits), returns a FLOAT IN ST0, which 0x005A145C (the CRT __ftol: ST0 -> EAX, plain RET)
//                                                                               // truncates right away: both calls are one naked thunk so that ST0 flows through untouched
// f = (float)n   (FILD dword / FSTP float, exactly as the original)
// p = *(uint32_t*)hit;                                                          // the first dword of the record, read AFTER the calls
// return 0x0051ABE0(this /*ECX*/, f, p + 0x28, p + 0xC, 0);                     // __thiscall, RET 16; EAX = its result
//
// EAX AT THE RET: entryEax / (r34 & ~0xFF) | AL / 0 / e1 / the 0x0051ABE0 result. Callee-EAX: vf34 on com and vf203 on e2 are virtual methods of classes loaded through pointers and may return without writing EAX, which hands
// back the EAX the original had at the call (com / the vtable pointer of e2); vf203's result is also dereferenced: both calls go through naked preload thunks, the lab mocks are naked pass-throughs that sometimes return
// their entry EAX unchanged. 0x0051ABE0 is a plain callee (not leaky per tools/audit_callee_eax.py, writes the full EAX); 0x00424330 writes the full EAX on every path. The other virtual results are overwritten before use.
// R2: the frame is 0x1C bytes: v, B, A are in one contiguous 7-dword array in the original's order; the lab mocks write all 12 bytes of A / B and all 4 bytes of v.
// x87: FILD / FSTP in an __asm block (int -> float rounding as the original), the distance goes through FSTP float; vf207's ST0 result is consumed by __ftol (the lab mock of 0x005A145C pops ST0 and logs it as a double).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZHITMAN2_BulletHitHandler.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg_n..arg_1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method (RET 4*n) that may return without writing EAX; a1 is the first C argument (pushed last)
__declspec(naked) uint32_t __stdcall ZHITMAN2_BulletHitHandler_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall ZHITMAN2_BulletHitHandler_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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
// push a2 ; push a1 ; mov ecx, ecxv ; call fn207 (RET 8, float result in ST0) ; call ftol (0x005A145C: ST0 -> EAX)
__declspec(naked) uint32_t __stdcall ZHITMAN2_BulletHitHandler_Vf207Ftol(uintptr_t fn207, uint32_t ecxv, uint32_t a1, uint32_t a2, uintptr_t ftol) {
    __asm {
        push dword ptr [esp + 16]       // a2
        push dword ptr [esp + 16]       // a1
        mov  ecx, [esp + 16]            // ecxv
        mov  edx, [esp + 12]            // fn207
        call edx
        call dword ptr [esp + 20]       // ftol (the callee popped both arguments)
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
inline uintptr_t slotOf(uint32_t obj, unsigned slot) {            // the vtable pointer of obj is read right before the call (`mov eax,[ebx]` / `mov edx,[ebp]`)
    return h2::rd<uint32_t>(ptr(h2::rd<uint32_t>(ptr(obj), 0)), slot * 4u);
}
}

uint32_t __fastcall ZHITMAN2_BulletHitHandler(void* self, uint32_t entryEax, const void* hit) {
    if ((h2::rd<uint32_t>(self, 0x440) & 0x40000u) != 0u) return entryEax;
    const void* const h0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t com = h2::callThis<uint32_t>(0x00422270, h0);
    uint32_t frame[7] = {0u, 0u, 0u, 0u, 0u, 0u, 0u};               // [0] v, [1..3] B, [4..6] A
    uint32_t* const v = &frame[0];
    uint32_t* const B = &frame[1];
    uint32_t* const A = &frame[4];
    const uint32_t r34 = ZHITMAN2_BulletHitHandler_CallEax2(slotOf(com, 34), com, com, u32(h2::gaddr(0x0068CA18)), u32(v));
    if (*v == 1u) {
        const uint8_t al = h2::rd<uint8_t>(self, 0xD45);
        if (al != 0u) return (r34 & 0xFFFFFF00u) | al;
    }
    const uint32_t id1 = h2::rd<uint32_t>(hit, 0xC);
    const void* const h1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t e1 = h2::callThis<uint32_t>(0x00424330, h1, id1);
    if (e1 == 0u) return e1;
    if (e1 == u32(self)) return e1;
    const uint32_t id2 = h2::rd<uint32_t>(hit, 0x8);
    const void* const h2p = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t e2 = h2::callThis<uint32_t>(0x00424330, h2p, id2);
    if (e2 == 0u) return e2;
    const uint32_t vt2 = h2::rd<uint32_t>(ptr(e2), 0);
    const uint32_t hh = ZHITMAN2_BulletHitHandler_CallEax0(h2::rd<uint32_t>(ptr(vt2), 0x32C), e2, vt2);
    if (hh == 0u) return hh;
    A[0] = 0u; A[1] = 0u; A[2] = 0u;
    B[0] = 0u; B[1] = 0u; B[2] = 0u;
    h2::vcall<uint32_t>(ptr(e1), 34, A);
    h2::vcall<uint32_t>(self, 34, B);
    const float dist = reinterpret_cast<float(__fastcall*)(void*, void*)>(h2::resolveCall(0x005C1E00))(A, B);
    float stored = dist;
    std::memcpy(v, &stored, 4);
    const uint32_t n = ZHITMAN2_BulletHitHandler_Vf207Ftol(slotOf(hh, 207), hh, e2, *v, h2::resolveCall(0x005A145C));
    uint32_t fbits = 0u;
    {
        float f;
        __asm {
            fild dword ptr [n]
            fstp dword ptr [f]
        }
        std::memcpy(&fbits, &f, 4);
    }
    const uint32_t p = h2::rd<uint32_t>(hit, 0);
    return h2::callThis<uint32_t>(0x0051ABE0, self, fbits, p + 0x28u, p + 0xCu, 0u);
}

} // namespace h2::impl
