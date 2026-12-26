// ZWinGfxHandler vtable slot 179 -- 0x004BC4E0 -- create a gfx sprite pair for an object and place a set of child items around it (centred on the sprite's size), or fail and release it.
//
//   uint32_t __thiscall ZWinGfxHandler_vf179(ZWinGfxHandler* this, ZGfxObj* a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18 (6 args; a2 and a5 are never read)
//
// Notation: [..]+k / vf(n) = virtual call through the vtable of the named object (vtable read at the point of use), E = EAX at the call (callee-EAX rule: every call below goes through a naked
// preload thunk with the EAX the original has there). The original reuses its own argument slots as locals (a3 <- r6, a4 <- F4, a6 <- r5): modelled by plain locals.
//   R1 = a1->vf158(0x0068AC44, 0x0068AC4C, 0, 1)                    [call [[a1]+0x278], E = vtable of a1];  if (R1 == 0) return 0;      // EAX = R1 = 0
//   R2 = this->vf176(R1, a3, a6)                                     [call [[this]+0x2C0], E = a3];  if (R2 == 0) { R1->vf127(1) [call [[R1]+0x1FC], E = R2 = 0]; return 0; }
//   r3 = (int) 2 * [[R2+8]+0x44]  (FLD / FADD ST0,ST0 / call __ftol 0x005A145C: the float stays in ST0 across the call)
//   R4 = this->vf178(R1, a6 + 0x14, r3 + 0x28, 0)                    [call [[this]+0x2C8], E = r3 + 0x28];  if (R4 == 0) { R1->vf127(1) [E = vtable of R1]; return 0; }
//   R4->vf145(0, 0, 100.0f)                                          [call [[R4]+0x244], E = R4]
//   Q = [R4+8];  r5 = (int) 2 * [Q+0x40];  r6 = (int) 2 * [Q+0x44]    (two FLD/FADD/__ftol sequences)
//   F1 = (float)(unsigned)((r6 >> 1) - 8),  F2 = (float)(unsigned)(r5 >> 1)       (FILD qword with a zero high dword, FSTP float)
//   R2->vf145(F2, F1, 80.0f)                                         [call [[R2]+0x244], vtable read after the two conversions, E = 0];   R2->vf143(0x44)  [call [[R2]+0x23C], E = vtable]
//   R7 = this->vf177(R1, [this+0x98], a4, 0x21)                      [call [[this]+0x2C4], E = a4];   R8 = this->vf177(R1, [this+0x98], a4, 0x22)  [E = a4; [this+0x98] and [this] RE-READ]
//   if (R7 == 0 && R8 != 0) { R1->vf127(1) [E = 0]; return 0; }
//   F3 = (float)(unsigned)((r5 >> 1) - 8);  F4 = (float)(unsigned)(r6 - 12);   R7->vf29({F3, F4, 80.0f})       [call [[R7]+0x74], E = vtable of R7; the argument is a pointer to 3 floats]
//   F5 = (float)(unsigned)((r5 >> 1) + 8);                                      R8->vf29({F5, F4, 80.0f})       [E = vtable of R8]
//   r9 = (int) ((float) [0x006A8C64]->+0x64 (FILD dword) - [Z+0x24]),  Z = [a1+8];  F6 = (float)(unsigned)((r9 - r5) >> 1);   r10 = (int)(([sys+0x68]) - [Z+0x28]);  F7 = (float)(unsigned)((r10 - r6) >> 1)
//   R1->vf29({F6, F7, 0.0f})                                                    [call [[R1]+0x74], vtable re-read, E = vtable];  return R1;
//
// NULL DEREFERENCES: R7 == 0 && R8 == 0 faults at `mov eax,[ebx]` (0x004BC675); R7 != 0 && R8 == 0 faults at `mov eax,[esi]` (0x004BC6A1): the original has this latent bug (the test is `R7 == 0 && R8 != 0`)
// and the reimplementation reads the same pointers in the same order, so it faults at the same point. The lab drives neither case (page 0 cannot be mapped).
// EAX AT THE RET: 0 on every failure path (`xor eax,eax`, or EAX = R1 = 0 on the first one) and R1 (`mov eax,edi`, full) on success; the result of the last vf29 call is dropped by the original. Callee-EAX: R1, R2, R4, R7, R8 are
// pointer results used afterwards and are therefore called with the original's EAX (thunks); the others are ignored by the original too.
// x87: every FLD/FADD/FILD/FSUB/FSTP + __ftol sequence is the original's own instruction sequence in naked helpers (ST0 stays live from the FLD to __ftol), conversions via FILD qword / FSTP float (test at FNLAB_PC=24/53/64).
// The 3-float arguments of the three vf29 calls live in the original at esp+0x18 (12 bytes right below the return address); here a 16-byte local array.
// Unchecked by the lab: the real targets of every slot (mocked; any class), __ftol is executed for real, the null-dereference paths above.
// Verified in the function lab (tests/lab/ZWinGfxHandler_vf179.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t slot(const void* vt, uintptr_t off) { return rd<uint32_t>(vt, off); }
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }

// Preload thunks: ECX = ecxv, EAX = eaxIn at the call, n stack arguments, callee pops them (thiscall RET 4n).
__declspec(naked) uint32_t __stdcall Wgh_CallE1(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 16]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall Wgh_CallE3(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
__declspec(naked) uint32_t __stdcall Wgh_CallE4(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
// fld float [pf]; fadd st0,st0; call __ftol  (ST0 live across the call)
__declspec(naked) uint32_t __stdcall Wgh_FtolDouble(uint32_t pf, uint32_t fnFtol) {
    __asm {
        mov  edx, [esp + 4]
        fld  dword ptr [edx]
        fadd st(0), st(0)
        call dword ptr [esp + 8]
        ret  8
    }
}
// fild dword [pInt]; fsub float [pFloat]; call __ftol
__declspec(naked) uint32_t __stdcall Wgh_FildSubFtol(uint32_t pInt, uint32_t pFloat, uint32_t fnFtol) {
    __asm {
        mov  eax, [esp + 4]
        fild dword ptr [eax]
        mov  edx, [esp + 8]
        fsub dword ptr [edx]
        call dword ptr [esp + 12]
        ret  12
    }
}
// FILD qword (zero high dword) ; FSTP float : the bits of (float)(unsigned)u
__declspec(noinline) uint32_t Wgh_CvtU32(uint32_t u) {
    uint32_t q[2] = {u, 0u};
    uint32_t bits;
    __asm {
        fild qword ptr [q]
        fstp dword ptr [bits]
    }
    return bits;
}
} // namespace

uint32_t __fastcall ZWinGfxHandler_vf179(void* self, void* /*edx*/, void* a1p, uint32_t /*a2*/, uint32_t a3, uint32_t a4, uint32_t /*a5*/, uint32_t a6) {
    const uint32_t me = A(self);
    const uint32_t a1 = A(a1p);
    const uint32_t ftol = h2::resolveCall(0x005A145C);
    const void* const vt1 = rdp(a1p, 0);
    const uint32_t r1 = Wgh_CallE4(slot(vt1, 0x278), a1, A(vt1), 0x0068AC44u, 0x0068AC4Cu, 0u, 1u);
    if (r1 == 0u) return 0u;
    const uint32_t r1c = r1;
    const void* const vtT = rdp(self, 0);
    const uint32_t r2 = Wgh_CallE3(slot(vtT, 0x2C0), me, a3, r1c, a3, a6);
    if (r2 == 0u) {
        const void* const vtR1 = rdp(P(r1c), 0);
        Wgh_CallE1(slot(vtR1, 0x1FC), r1c, r2, 1u);
        return 0u;
    }
    const uint32_t r3 = Wgh_FtolDouble(A(rdp(P(r2), 8)) + 0x44u, ftol);
    const void* const vtT2 = rdp(self, 0);
    const uint32_t r4 = Wgh_CallE4(slot(vtT2, 0x2C8), me, r3 + 0x28u, r1c, a6 + 0x14u, r3 + 0x28u, 0u);
    if (r4 == 0u) {
        const void* const vtR1 = rdp(P(r1c), 0);
        Wgh_CallE1(slot(vtR1, 0x1FC), r1c, A(vtR1), 1u);
        return 0u;
    }
    const void* const vtR4 = rdp(P(r4), 0);
    Wgh_CallE3(slot(vtR4, 0x244), r4, r4, 0u, 0u, 0x42C80000u);
    const uint32_t q = A(rdp(P(r4), 8));
    const uint32_t r5 = Wgh_FtolDouble(q + 0x40u, ftol);
    const uint32_t r6 = Wgh_FtolDouble(q + 0x44u, ftol);
    const void* const vtR2 = rdp(P(r2), 0);
    const uint32_t f1 = Wgh_CvtU32((r6 >> 1) - 8u);
    const uint32_t f2 = Wgh_CvtU32(r5 >> 1);
    Wgh_CallE3(slot(vtR2, 0x244), r2, 0u, f2, f1, 0x42A00000u);
    const void* const vtR2b = rdp(P(r2), 0);
    Wgh_CallE1(slot(vtR2b, 0x23C), r2, A(vtR2b), 0x44u);
    const uint32_t eng1 = rd<uint32_t>(self, 0x98);
    const void* const vtT3 = rdp(self, 0);
    const uint32_t r7 = Wgh_CallE4(slot(vtT3, 0x2C4), me, a4, r1c, eng1, a4, 0x21u);
    const uint32_t eng2 = rd<uint32_t>(self, 0x98);
    const void* const vtT4 = rdp(self, 0);
    const uint32_t r8 = Wgh_CallE4(slot(vtT4, 0x2C4), me, a4, r1c, eng2, a4, 0x22u);
    if (r7 == 0u && r8 != 0u) {
        const void* const vtR1 = rdp(P(r1c), 0);
        Wgh_CallE1(slot(vtR1, 0x1FC), r1c, 0u, 1u);
        return 0u;
    }
    uint32_t vec[4];
    const uint32_t f3 = Wgh_CvtU32((r5 >> 1) - 8u);
    const uint32_t f4 = Wgh_CvtU32(r6 - 12u);
    const void* const vt7 = rdp(P(r7), 0);                              // faults when R7 == 0, like the original
    vec[0] = f3; vec[1] = f4; vec[2] = 0x42A00000u; vec[3] = 0u;
    Wgh_CallE1(slot(vt7, 0x74), r7, A(vt7), A(vec));
    const void* const vt8 = rdp(P(r8), 0);                              // faults when R8 == 0, like the original
    const uint32_t f5 = Wgh_CvtU32((r5 >> 1) + 8u);
    vec[0] = f5; vec[1] = f4; vec[2] = 0x42A00000u;
    Wgh_CallE1(slot(vt8, 0x74), r8, A(vt8), A(vec));
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t z = A(rdp(a1p, 8));
    const uint32_t r9 = Wgh_FildSubFtol(A(sys) + 0x64u, z + 0x24u, ftol);
    const uint32_t f6 = Wgh_CvtU32((r9 - r5) >> 1);
    const uint32_t r10 = Wgh_FildSubFtol(A(sys) + 0x68u, z + 0x28u, ftol);
    const uint32_t f7 = Wgh_CvtU32((r10 - r6) >> 1);
    const void* const vt1c = rdp(P(r1c), 0);
    vec[0] = f6; vec[1] = f7; vec[2] = 0u;
    Wgh_CallE1(slot(vt1c, 0x74), r1c, A(vt1c), A(vec));
    return r1c;
}

} // namespace h2::impl
