// ZGROUP vtable slot 106 -- 0x0043FA10 -- create a child object through this.vf105, hand it its parameters, copy the child's list into a local container and run a start-up sequence on every
// geometry object of that list.
//
//   uint32_t __thiscall ZGROUP_vf106(ZGROUP* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);        // RET 0x1C
//   EAX: 0 when this.vf105 returns null or when the final 0x00424320(ebx) is null, else EDI (the child, vf105's result).
//
//   edi = this.vf105(a1, a4, a5, a6, a7);                          // +0x1A4, RET 0x14; EAX = the vtable pointer at the call (callee-EAX) -> naked thunk
//   if (!edi) return 0;
//   ebx = 0x00424310(sys[0x98], edi);                              // thiscall RET 4 (GeomRef conversion thunks 0x424300 / 0x424310 / 0x424320: `mov ecx,[ecx+4]; jmp 0x428470`, RET 4)
//   if (a2 && a3) edi.vf30(a2, a3);                                // +0x78, 2 args
//   O.ctor() = 0x005AE590;   p = edi[2]; P = p;
//   while (p) { O.add( 0x00424300(sys[0x98], p) ) /* 0x005ADEC0, RET 4 */;  edi.vf21(&P) /* +0x54, RET 4 */;  p = P; }
//   O.begin(&X) = 0x005AE270;  esi = O.next(&X) = 0x005AE2D0;
//   while (X[0] != 0) {                                            // do-while after the first test
//       q = 0x00424320(sys[0x98], esi);  P = q;
//       if (q && !(q[0x3C] & 0x800000)) {
//           if (q[0x54]) q[0x54].vf82();                           // +0x148, no args
//           if (0x00424320(esi)) { 0x005BDB80(P, 1, 0, 0, 0);      // thiscall RET 16
//               if (0x00424320(esi)) { 0x005BDB80(P, 2, 0, 0, 0);
//                   if (0x00424320(esi)) { 0x005BBFA0(P, 0x800000, 0);                       // thiscall RET 8
//                       if (P[0x54]) P[0x54].vf83();               // +0x14C, no args
//                       0x00424320(esi); } } }
//       }
//       esi = O.next(&X);
//   }
//   r = 0x00424320(sys[0x98], ebx);  O.dtor() = 0x005AE5C0;  return r ? edi : 0;
//
// FRAME (R2): the original reserves 0xBC bytes of locals: [0] P (4 bytes), [4..0x10) X (12-byte iterator), [0x10..0xBC) O (the container, 0xAC bytes). `frame[0xBC]` has the same layout.
// The SEH frame / state variable are not reproduced. Global read: 0x006A8C64 (pointer, re-read before every use). The tested direct calls' results (0x424320) are used as pointers; 0x005AE2D0 writes
// EAX on every path (checked in tools/lab for GetDLCFiles).
// UNCHECKED by the lab: RET counts of the virtual slots (assumed to pop exactly the pushed arguments) and the real classes of O (0x005Axxxx = ZWINOBJSPRITEHOLDER container), of the child
// and of the geometry object (vf82/vf83).
// Verified in the function lab (tests/lab/ZGROUP_vf106.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* Eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }

// ecx = this ; eax = [ecx] ; push a7,a6,a5,a4,a1 ; call [eax+0x1A4] ; ret 24        (this.vf105, RET 0x14; EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZGROUP_vf106_Vf105(void* /*self*/, uint32_t /*a1*/, uint32_t /*a4*/, uint32_t /*a5*/, uint32_t /*a6*/, uint32_t /*a7*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [eax + 0x1A4]
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZGROUP_vf106(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    uint8_t frame[0xBC];
    uint8_t* const Pl = frame;
    uint8_t* const X = frame + 4;
    uint8_t* const O = frame + 0x10;
    const uint32_t edi = ZGROUP_vf106_Vf105(self, a1, a4, a5, a6, a7);
    if (edi == 0) return 0u;
    const uint32_t ebx = h2::callThis<uint32_t>(0x00424310, Eng(), edi);
    if (a2 != 0 && a3 != 0) h2::vcall<uint32_t>(P(edi), 30, a2, a3);
    h2::callThis<uint32_t>(0x005AE590, O);
    {
        const uint32_t p0 = h2::rd<uint32_t>(P(edi), 8);
        h2::wr<uint32_t>(Pl, 0, p0);
        if (p0 != 0) {
            uint32_t p = p0;
            do {
                const uint32_t g = h2::callThis<uint32_t>(0x00424300, Eng(), p);
                h2::callThis<uint32_t>(0x005ADEC0, O, g);
                h2::vcall<uint32_t>(P(edi), 21, A(Pl));
                p = h2::rd<uint32_t>(Pl, 0);
            } while (p != 0);
        }
    }
    h2::callThis<uint32_t>(0x005AE270, O, A(X));
    uint32_t esi = h2::callThis<uint32_t>(0x005AE2D0, O, A(X));
    if (h2::rd<uint32_t>(X, 0) != 0) {
        do {
            const uint32_t q = h2::callThis<uint32_t>(0x00424320, Eng(), esi);
            h2::wr<uint32_t>(Pl, 0, q);
            if (q != 0 && !(h2::rd<uint32_t>(P(q), 0x3C) & 0x800000u)) {
                const uint32_t t = h2::rd<uint32_t>(P(q), 0x54);
                if (t != 0) h2::vcall<uint32_t>(P(t), 82);
                if (h2::callThis<uint32_t>(0x00424320, Eng(), esi) != 0) {
                    h2::callThis<uint32_t>(0x005BDB80, P(h2::rd<uint32_t>(Pl, 0)), 1u, 0u, 0u, 0u);
                    if (h2::callThis<uint32_t>(0x00424320, Eng(), esi) != 0) {
                        h2::callThis<uint32_t>(0x005BDB80, P(h2::rd<uint32_t>(Pl, 0)), 2u, 0u, 0u, 0u);
                        if (h2::callThis<uint32_t>(0x00424320, Eng(), esi) != 0) {
                            h2::callThis<uint32_t>(0x005BBFA0, P(h2::rd<uint32_t>(Pl, 0)), 0x800000u, 0u);
                            const uint32_t t2 = h2::rd<uint32_t>(P(h2::rd<uint32_t>(Pl, 0)), 0x54);
                            if (t2 != 0) h2::vcall<uint32_t>(P(t2), 83);
                            h2::callThis<uint32_t>(0x00424320, Eng(), esi);
                        }
                    }
                }
            }
            esi = h2::callThis<uint32_t>(0x005AE2D0, O, A(X));
        } while (h2::rd<uint32_t>(X, 0) != 0);
    }
    const uint32_t r = h2::callThis<uint32_t>(0x00424320, Eng(), ebx);
    h2::callThis<uint32_t>(0x005AE5C0, O);
    return r != 0 ? edi : 0u;
}

} // namespace h2::impl
