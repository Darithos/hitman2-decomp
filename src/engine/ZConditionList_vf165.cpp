// ZConditionList vtable slot 165 -- 0x0046ECB0 -- walk the geometry-reference list a4 and stamp every item whose object is closer than 300 units to the position of a6 (distance^2 < 90000.0)
// with the current counter a7[1] (item+8) and the global time value sys[0x38] (item+0x18); finally store a2 / sys[0x38] into a7 and report through *a1 whether a5 is near this+0x46.
//
//   uint32_t __thiscall ZConditionList_vf165(ZConditionList* this, uint32_t* a1, uint32_t a2, uint32_t a3, void* a4, const float* a5, void* a6, uint32_t* a7);   // RET 0x1C
//   EAX: always written. Path A (a7[4] float != 0.0f, i.e. FCOMP [0x63B7F0] not "equal"): EAX = a1 (and *a1 = 1). Path B (a7[4] == 0.0f): EAX = (EAX left by 0x005C1E70 & 0xFFFF0000) | FNSTSW AX
//   of the compare with [0x648194] (live x87 status word; 0x005C1E70 leaves the address of its own stack local in EAX, so the high half is a stack address: not semantic), and *a1 = 2 when
//   that distance^2 < 1000000.0.
//
//   a7[1]++; if (&a7[5] != &sys[0x38]) a7[5] = sys[0x38];  ebp = a7[1];
//   if (a3 != a6) {
//       V = {0,0,0}; a6.vf34(&V);                                     // slot 34 (+0x88), RET 4
//       if (a4) {
//           a4.vf18(&A);  item = a4.vf20(&A);                         // iterator begin (+0x48, RET 4), next (+0x50, RET 4: EAX preloaded like the original: &A, later the vtable pointer)
//           while (A[0] != 0) {
//               obj = 0x00424330(ECX = sys[0x98], item[0]);           // GeomRefToPtr (RET 4); NOT null-checked
//               W = {0,0,0}; obj.vf34(&W);
//               d = 0x005C1E70(ECX = &V, EDX = &W);                    // squared distance in ST0
//               if (d < 90000.0f) {  item[2] = ebp;  if (&item[6] != &sys[0x38]) item[6] = sys[0x38]; }     // FCOMP [0x648198]; FNSTSW; TEST AH,5; JP skip
//               if (item[8] == a2) { item[9] = 0x7FFFFC00 (unless &item[9] is the address of the stack argument a6: never); item[8] = 0; }
//               item = a4.vf20(&A);
//           }
//       }
//   }
//   a7[7] = a2;  if (&a7[8] != &sys[0x38]) a7[8] = sys[0x38];
//   ... then the two compares described under EAX.
//
// FRAME (R2): the original reserves 0x28 bytes of locals: [0] this, [4..0x10) W, [0x10..0x1C) V, [0x1C..0x28) iterator A. The local `frame[0x28]` has the same layout, so a callee that
// writes more than 12 bytes from V / W lands where it does in the original.
// x87: the compares are done in naked `__asm` helpers so the live FPU state (status word, NaN handling, TOP) is the original's.
// Callee-EAX: vf20 is called through a naked thunk that preloads EAX like the original. 0x00424330 writes all of EAX on every path (only its result is used as a pointer).
// UNCHECKED by the lab: the real classes of a4 (RET counts of vf18/vf20 assumed 4), of a6 / the geometry object (vf34 RET 4); the stack-address compare `item+0x24 == &a6` (never true) is not
// reproduced. Global read: 0x006A8C64 (pointer).
// Verified in the function lab (tests/lab/ZConditionList_vf165.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ecx = list ; eax = eaxIn ; edx = [ecx] ; push it ; call [edx+0x50] ; ret 12        (vf20 iterator next, RET 4; EAX preloaded like the original)
__declspec(naked) uint32_t __stdcall ZConditionList_vf165_Next(void* /*list*/, uint32_t /*eaxIn*/, void* /*it*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x50]
        ret  12
    }
}

// ST0 = fn(ECX = &V, EDX = &W) ; fcomp [0x648198] ; fnstsw ax ; test ah,5 ; jp skip   -> returns 1 when NOT skipped (distance < 90000.0), else 0
__declspec(naked) uint32_t __stdcall ZConditionList_vf165_Near(uintptr_t /*fn*/, void* /*v*/, void* /*w*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [esp + 4]
        fcomp dword ptr ds:[0x00648198]
        fnstsw ax
        test ah, 5
        jp   skip
        mov  eax, 1
        ret  12
    skip:
        xor  eax, eax
        ret  12
    }
}

// fld [p] ; fcomp [0x63B7F0] ; fnstsw ax        -> returns the status word in AX (EAX high half = whatever)
__declspec(naked) uint32_t __stdcall ZConditionList_vf165_CmpZero(const void* /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        xor  eax, eax
        fld  dword ptr [ecx]
        fcomp dword ptr ds:[0x0063B7F0]
        fnstsw ax
        ret  4
    }
}

// ST0 = fn(ECX = a5, EDX = this+0x46) ; fcomp [0x648194] ; fnstsw ax        -> EAX = (EAX of fn & 0xFFFF0000) | status word
__declspec(naked) uint32_t __stdcall ZConditionList_vf165_CmpFar(uintptr_t /*fn*/, const void* /*a5*/, void* /*pos*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [esp + 4]
        fcomp dword ptr ds:[0x00648194]
        fnstsw ax
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZConditionList_vf165(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, void* a4, const void* a5, void* a6, void* a7) {
    uint8_t frame[0x28];
    uint8_t* const W = frame + 4;
    uint8_t* const V = frame + 0x10;
    uint8_t* const It = frame + 0x1C;
    if (A(a6) != a3) {
        h2::wr<uint32_t>(a7, 4, h2::rd<uint32_t>(a7, 4) + 1u);
        {
            const uint8_t* const sys = static_cast<const uint8_t*>(h2::gp(0x006A8C64));
            uint8_t* const dst = static_cast<uint8_t*>(a7) + 0x14;
            if (dst != sys + 0x38) h2::wr<uint32_t>(a7, 0x14, h2::rd<uint32_t>(sys, 0x38));
        }
        const uint32_t ebp = h2::rd<uint32_t>(a7, 4);
        h2::wr<uint32_t>(V, 0, 0u);
        h2::wr<uint32_t>(V, 4, 0u);
        h2::wr<uint32_t>(V, 8, 0u);
        h2::vcall<uint32_t>(a6, 34, A(V));
        if (a4 != nullptr) {
            h2::vcall<uint32_t>(a4, 18, A(It));
            uint32_t item = ZConditionList_vf165_Next(a4, A(It), It);
            if (h2::rd<uint32_t>(It, 0) != 0) {
                do {
                    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(P(item), 0));
                    h2::wr<uint32_t>(W, 0, 0u);
                    h2::wr<uint32_t>(W, 4, 0u);
                    h2::wr<uint32_t>(W, 8, 0u);
                    h2::vcall<uint32_t>(P(obj), 34, A(W));
                    if (ZConditionList_vf165_Near(h2::resolveCall(0x005C1E70), V, W) != 0) {
                        void* const it = P(item);
                        h2::wr<uint32_t>(it, 8, ebp);
                        const uint8_t* const sys = static_cast<const uint8_t*>(h2::gp(0x006A8C64));
                        uint8_t* const dst = static_cast<uint8_t*>(it) + 0x18;
                        if (dst != sys + 0x38) h2::wr<uint32_t>(it, 0x18, h2::rd<uint32_t>(sys, 0x38));
                    }
                    void* const it = P(item);
                    if (h2::rd<uint32_t>(it, 0x20) == a2) {
                        h2::wr<uint32_t>(it, 0x24, 0x7FFFFC00u);
                        h2::wr<uint32_t>(it, 0x20, 0u);
                    }
                    item = ZConditionList_vf165_Next(a4, h2::rd<uint32_t>(a4, 0), It);
                } while (h2::rd<uint32_t>(It, 0) != 0);
            }
        }
    }
    h2::wr<uint32_t>(a7, 0x1C, a2);
    {
        const uint8_t* const sys = static_cast<const uint8_t*>(h2::gp(0x006A8C64));
        uint8_t* const dst = static_cast<uint8_t*>(a7) + 0x20;
        if (dst != sys + 0x38) h2::wr<uint32_t>(a7, 0x20, h2::rd<uint32_t>(sys, 0x38));
    }
    const uint32_t sw = ZConditionList_vf165_CmpZero(static_cast<const uint8_t*>(a7) + 0x10);
    const uint32_t ah = (sw >> 8) & 0x44u;
    if (ah == 0x40u || ah == 0x04u) {                                 // JNP taken: exactly one of C3 / C2 set (equal)
        const uint32_t r = ZConditionList_vf165_CmpFar(h2::resolveCall(0x005C1E70), a5, static_cast<uint8_t*>(self) + 0x46);
        const uint32_t ah2 = (r >> 8) & 5u;
        if (ah2 == 1u || ah2 == 4u) h2::wr<uint32_t>(P(a1), 0, 2u);   // JP not taken: exactly one of C0 / C2 set
        return r;
    }
    h2::wr<uint32_t>(P(a1), 0, 1u);
    return a1;
}

} // namespace h2::impl
