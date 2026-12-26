// ZPlayer vtable slot 55 -- 0x0045BEF0 -- run the base handler 0x0047CB20; when the byte at +0xB11 is set, hand two derived vectors (from vf348's matrix/vector) to the two objects.
//
//   uint32_t __thiscall ZPlayer_vf055(ZPlayer* this, void* a1, void* a2, void* a3, void* a4);   // RET 16; EAX: see below (a1 and a2 are objects with a vtable)
//
// r0 = callThis(0x0047CB20, this, a1, a2, a3, a4);                            // __thiscall, RET 16, the four arguments are forwarded unchanged
// if (this->byte[0xB11] == 0) return r0 & 0xFFFFFF00;                         // `mov al,[esi+0xb11] ; test al,al ; jz`: AL = 0, bits 8..31 are the callee's
// float A[3], C1[3], C2[3], M[9];                                              // ONE 72-byte frame (sub esp,0x48), in this order: A at +0, C1 at +0xC, C2 at +0x18, M at +0x24
// this.vf348(&M, &A);                                                         // fills the vector A and the 3x3 matrix M (all nine dwords)
// C1 = A;  C2 = A;                                                            // plain dword copies, made after vf348 and BEFORE the calls below
// a2.vf38(&M, &A);                                                            // slot 38  = [vtable+0x98]
// a1.vf107(&M, &A, this+0x585);                                               // slot 107 = [vtable+0x1AC]
// C2.y = C2.y - this->float[0x589];   C1.y = C1.y - this->float[0x59D];       // x87 FLD / FSUB m32 / FSTP m32 (in an __asm block: the live precision control and NaN rules apply)
// a2.vf36(&C2);  a2.vf36(&C1);                                                // slot 36  = [vtable+0x90]
// return a1.vf109(&C2, &C1, 0x2D);                                            // slot 109 = [vtable+0x1B4]; EAX is that call's result
//
// EAX AT THE RET: the full path ends with the vf109 result (a callee that writes no EAX would leave a stack address of the original's frame there: not reproducible, and no caller
// can depend on it); the early path is the base handler's EAX with AL cleared. The floats at +0x589 / +0x59D are read AFTER vf107 returned.
// Verified in the function lab (tests/lab/ZPlayer_vf055.cpp), also at x87 precision control 24 / 53 / 64. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf055(void* self, void* /*edx*/, void* a1, void* a2, void* a3, void* a4) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0047CB20, self, a1, a2, a3, a4);
    if (rd<uint8_t>(self, 0xB11) == 0) return r0 & 0xFFFFFF00u;
    uint32_t frame[18];                                      // the original: sub esp,0x48 -- A = frame[0..2], C1 = frame[3..5], C2 = frame[6..8], M = frame[9..17] (36 bytes: a whole matrix)
    uint32_t* const A = &frame[0];
    uint32_t* const C1 = &frame[3];
    uint32_t* const C2 = &frame[6];
    uint32_t* const M = &frame[9];
    h2::vcall<void>(self, 348, M, A);
    const uint32_t f0 = A[0];
    const uint32_t f1 = A[1];
    const uint32_t f2 = A[2];
    C2[1] = f1;
    C1[1] = f1;
    C2[2] = f2;
    C1[2] = f2;
    C2[0] = f0;
    C1[0] = f0;
    h2::vcall<void>(a2, 38, M, A);
    h2::vcall<void>(a1, 107, M, A, static_cast<uint8_t*>(self) + 0x585);
    const void* const p589 = static_cast<const uint8_t*>(self) + 0x589;
    const void* const p59D = static_cast<const uint8_t*>(self) + 0x59D;
    uint32_t* const c2y = &C2[1];
    uint32_t* const c1y = &C1[1];
    __asm {
        mov   eax, c2y
        mov   edx, p589
        fld   dword ptr [eax]
        fsub  dword ptr [edx]
        fstp  dword ptr [eax]
        mov   eax, c1y
        mov   edx, p59D
        fld   dword ptr [eax]
        fsub  dword ptr [edx]
        fstp  dword ptr [eax]
    }
    h2::vcall<void>(a2, 36, C2);
    h2::vcall<void>(a2, 36, C1);
    return h2::vcall<uint32_t>(a1, 109, C2, C1, 0x2Du);
}

} // namespace h2::impl
