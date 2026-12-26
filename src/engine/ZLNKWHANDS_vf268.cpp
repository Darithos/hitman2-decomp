// ZLNKWHANDS vtable slot 268 -- 0x00481510 -- hands vs. the reference object: build a "line from the hands object's position to the engine object's position" record and ask the physics object (sys->0x98->0xAD8, slot 177) about it.
//
//   uint32_t __thiscall ZLNKWHANDS_vf268(ZLNKWHANDS* this);          // plain RET; the second parameter is the caller's EAX (entryEax); EAX = see below
//
// if (this->0x3C9 == 0) return entryEax & 0xFFFFFF00;                               // `mov al,[this+0x3C9]` ... `xor al,al`: bits 8..31 = the caller's EAX
// esi = this.vf311();  if (esi == 0) return 0;                                      // vtable +0x4DC, no stack args; EAX = esi = 0
// ebp = esi.vf201();   if (ebp == 0) return 0;                                      // vtable +0x324; EAX = ebp = 0
// r1 = 0x0046FDD0(this + 0x293);                                                    // __thiscall, no stack args: the dword at this+0x2CC
// edi = 0x00424330(([0x006A8C64])->0x98 /*ECX*/, r1);  if (edi == 0) return 0;      // GeomRefToPtr, __thiscall, 1 stack arg; EAX = edi = 0
// P = { *(ebp->0x8 + 0x24), +0x28, +0x2C };  esi.vf34(P);                           // vtable +0x88, 1 stack arg (12-byte local); P is overwritten by the callee
// Q = {0, 0, 0};  edi.vf34(Q);                                                      // 12-byte local
// Q[k] = Q[k] - P[k]  (x87: FLD [Q] / FSUB [P] ... FXCH ST2, three FSTP float, in place);
// uint8_t M[0x70];  0x005C5CC0(M);                                                  // __thiscall, no stack args: M[0x34] = 1.0f, M[0x44] = 0, M[0x6C] = 1 (the rest stays uninitialised)
// M[0..2] = P;  M[3..5] = Q;                                                        // dword copies
// ([0x006A8C64]->0x98->0xAD8).vf177(M, 0, 2, -1, 1, 0);                             // vtable +0x2C4, 6 stack args (RET 0x18); the callee may write the whole 0x70-byte local
// r2 = 0x0046FDD0(this + 0x293);
// return (r2 & 0xFFFFFF00) | (M[0x44] == r2);                                       // `xor ecx,ecx; cmp edx,eax; setz cl; mov al,cl`: EAX = r2 with AL replaced by 0/1
// Callee-EAX: the result of 0x0046FDD0 writes all of EAX (audit: not leaky) so r2's upper bits ARE the returned bits 8..31. The slot-177 / slot-201 / slot-34 results are dropped or tested for zero
// (a zero test makes EAX == 0 exactly); their leaky targets in other classes would only change the pointer values the original itself uses (listed in the hand-back, same exposure as earlier waves).
// Frame (R2): the original's 0x90-byte frame holds P at +0x00 (12 bytes), Q at +0x0C (12), two pointer spills, M at +0x20 (0x70 bytes up to the return address); locals are sized from that.
// Global read: 0x006A8C64 (pointer, read twice; the engine object at +0x98 is dereferenced for the +0xAD8 pointer). Verified in tests/lab/ZLNKWHANDS_vf268.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// dst[k] = dst[k] - src[k], k = 0..2: the original's FLD / FSUB / FLD / FSUB / FLD / FSUB / FXCH ST2 / FSTP x3 (all in one x87 sequence, three float stores at the end)
inline void ZLNKWHANDS_vf268_Sub3(uint32_t* dst, const uint32_t* src) {
    __asm {
        mov  ecx, dst
        mov  edx, src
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
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf268(void* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0x3C9) == 0) return entryEax & 0xFFFFFF00u;
    void* const esi = h2::vcall<void*>(self, 311);
    if (esi == nullptr) return 0u;
    void* const ebp = h2::vcall<void*>(esi, 201);
    if (ebp == nullptr) return 0u;
    const void* const sub = static_cast<uint8_t*>(self) + 0x293;
    const uint32_t r1 = h2::callThis<uint32_t>(0x0046FDD0, sub);
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const edi = h2::callThis<void*>(0x00424330, eng, r1);
    if (edi == nullptr) return 0u;
    uint32_t P[3];
    uint32_t Q[3];
    const void* const src = h2::rdp(ebp, 0x8);
    P[0] = h2::rd<uint32_t>(src, 0x24);
    P[1] = h2::rd<uint32_t>(src, 0x28);
    P[2] = h2::rd<uint32_t>(src, 0x2C);
    h2::vcall<uint32_t>(esi, 34, P);
    Q[0] = 0u;
    Q[1] = 0u;
    Q[2] = 0u;
    h2::vcall<uint32_t>(edi, 34, Q);
    ZLNKWHANDS_vf268_Sub3(Q, P);
    alignas(4) uint8_t M[0x70];
    h2::callThis<uint32_t>(0x005C5CC0, M);
    h2::wr<uint32_t>(M, 0x00, P[0]);
    h2::wr<uint32_t>(M, 0x04, P[1]);
    h2::wr<uint32_t>(M, 0x08, P[2]);
    h2::wr<uint32_t>(M, 0x0C, Q[0]);
    h2::wr<uint32_t>(M, 0x10, Q[1]);
    h2::wr<uint32_t>(M, 0x14, Q[2]);
    const void* const phys = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    h2::vcall<uint32_t>(phys, 177, static_cast<void*>(M), 0u, 2u, 0xFFFFFFFFu, 1u, 0u);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0046FDD0, sub);
    return (r2 & 0xFFFFFF00u) | (h2::rd<uint32_t>(M, 0x44) == r2 ? 1u : 0u);
}

} // namespace h2::impl
