// ZTreeGroup vtable slot 202 -- 0x00456D00 -- collect the tree-group objects hit by a box query and cull the ones rejected by a visibility test (x87).
//
//   uint32_t __thiscall ZTreeGroup_vf202(ZTreeGroup* this, void** list /*a0*/, uint32_t a1, uint32_t a2, void* a3, const float* centre /*a4*/, const float* extent /*a5*/,
//                                        uint32_t a6, uint32_t flag /*a7, read as a byte*/);       // RET 0x20 (8 stack arguments); EAX see below
//
//   e = this->slot201(a2);  if (!e) return 0;                                            // 0x324; `test edi,edi`: EAX = e = 0
//   A (0x54 bytes at frame+0x44) = 0x005C83A0();  A+0x4C = a1; A+0x44 = a6; A+0x48 = list; A+0x50 = 0; A+4 = 0x455430;      // a query record on the stack
//   B = *extent (3 dwords, frame+0x08);  0x005C5FC0(ecx = a3, edx = &B);
//   C = centre - B (x87 per component, frame+0x14);  D = centre + B (frame+0x20);
//   e->slot7(&A, &C, &D);                                                               // 0x1C, RET 12: fills A+0x50 = the number of hits and the hits in list[]
//   n = A+0x50;  if (!(flag & 0xFF)) return n;                                          // `mov al,[esp+0x110]`; EAX = n (re-read AFTER the call)
//   if (n == 0) return 0;
//   H = *centre (3 dwords, frame+0x2C);  0x005C2080(ecx = &E (frame+0x98), edx = a3);  this->slot39(&E, &H);       // 0x9C, RET 8
//   for (j = 0, last = &list[n-1]; ; ) {                                                // cull: swap-remove
//       item = list[j];  0x005BCC50(item, &G (frame+0x38));  0x005C2BE0(&F (frame+0xBC));  0x005BCED0(item, &F, &G);
//       ok = 0x005C4D00(ecx = &E, edx = &H, a5, &F, &G, item + 0x40) & 0xFF;            // RET 16
//       if (!ok) { list[j] = *last; --j; --n; --last; }
//       if (++j == n) break;
//   }
//   return n;
//
// EAX AT THE RET: 0 / n / the final n (always loaded explicitly: `mov eax,[esp+0xa4]`, `mov eax,ebx`); the results of the helper calls are never returned, and slot 201's EAX is the tested
// value itself. The helper call results other than 0x005C4D00's AL are ignored.
// R2: the original's frame is 0xE0 bytes of locals and the callees get addresses inside it (A, B, C, D, G, H, E, F): the locals here are ONE 0xE0-byte array laid out at the same offsets,
// so a callee writing the whole region of one of them behaves the same.
// x87: C and D are computed with FLD/FSUB|FADD m32 pairs and stored with FSTP after all three, exactly as the original (NaN propagation, precision control).
// ARITY: slot 201 RET 4, slot 7 RET 12, slot 39 RET 8, 0x005BCC50 RET 4, 0x005BCED0 RET 8, 0x005C4D00 RET 16, 0x005C5FC0 / 0x005C2080 (ecx, edx) RET 0, 0x005C83A0 / 0x005C2BE0 (ecx) RET 0.
// Verified in the function lab (tests/lab/ZTreeGroup_vf202.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; call fn   (callee RET 0)
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf202_CallEE(uintptr_t fn, uint32_t ecxv, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
// ecx = ecxv ; edx = edxv ; push p3,p2,p1,p0 ; call fn   (callee RET 16; p0 is the first argument)
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf202_CallEE4(uintptr_t fn, uint32_t ecxv, uint32_t edxv, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        call dword ptr [esp + 20]
        ret  28
    }
}
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// dst[i] = x[i] - y[i]  (three FLD/FSUB pairs, then three FSTP in order, like the original)
inline void Vec3Sub(const void* x, const void* y, void* dst) {
    __asm {
        mov  edx, x
        mov  eax, y
        mov  ecx, dst
        fld  dword ptr [edx]
        fsub dword ptr [eax]
        fld  dword ptr [edx + 4]
        fsub dword ptr [eax + 4]
        fld  dword ptr [edx + 8]
        fsub dword ptr [eax + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
inline void Vec3Add(const void* x, const void* y, void* dst) {
    __asm {
        mov  edx, x
        mov  eax, y
        mov  ecx, dst
        fld  dword ptr [edx]
        fadd dword ptr [eax]
        fld  dword ptr [edx + 4]
        fadd dword ptr [eax + 4]
        fld  dword ptr [edx + 8]
        fadd dword ptr [eax + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf202(void* self, void* /*edx*/, void* list, uint32_t a1, uint32_t a2, void* a3, const void* centre, const void* extent, uint32_t a6, uint32_t a7) {
    alignas(4) uint8_t fr[0xE0];
    uint8_t* const A = fr + 0x44;
    uint8_t* const B = fr + 0x08;
    uint8_t* const C = fr + 0x14;
    uint8_t* const D = fr + 0x20;
    uint8_t* const H = fr + 0x2C;
    uint8_t* const G = fr + 0x38;
    uint8_t* const E = fr + 0x98;
    uint8_t* const F = fr + 0xBC;
    const uint32_t e = h2::vcall<uint32_t>(self, 201, a2);
    if (e == 0u) return e;
    h2::callThis<uint32_t>(0x005C83A0, A);
    h2::wr<uint32_t>(A, 0x4C, a1);
    const uint32_t b0 = h2::rd<uint32_t>(extent, 0);
    h2::wr<uint32_t>(A, 0x44, a6);
    const uint32_t b1 = h2::rd<uint32_t>(extent, 4);
    const uint32_t b2 = h2::rd<uint32_t>(extent, 8);
    h2::wr<uint32_t>(B, 0, b0);
    h2::wr<uint32_t>(B, 4, b1);
    h2::wr<uint32_t>(A, 0x50, 0u);
    h2::wr<uint32_t>(A, 0x04, 0x00455430u);
    h2::wr<uint32_t>(A, 0x48, P(list));
    h2::wr<uint32_t>(B, 8, b2);
    ZTreeGroup_vf202_CallEE(h2::resolveCall(0x005C5FC0), P(a3), P(B));
    Vec3Sub(centre, B, C);
    Vec3Add(centre, B, D);
    h2::vcall<uint32_t>(PP(e), 7, P(A), P(C), P(D));
    uint32_t n = h2::rd<uint32_t>(A, 0x50);
    if ((a7 & 0xFFu) == 0u) return n;
    if (n == 0u) return n;
    h2::wr<uint32_t>(H, 0, h2::rd<uint32_t>(centre, 0));
    h2::wr<uint32_t>(H, 4, h2::rd<uint32_t>(centre, 4));
    h2::wr<uint32_t>(H, 8, h2::rd<uint32_t>(centre, 8));
    ZTreeGroup_vf202_CallEE(h2::resolveCall(0x005C2080), P(E), P(a3));
    h2::vcall<uint32_t>(self, 39, P(E), P(H));
    n = h2::rd<uint32_t>(A, 0x50);
    uint32_t j = 0;
    uint32_t last = P(list) + n * 4u - 4u;
    if (n == 0u) return n;
    do {
        const uint32_t item = h2::rd<uint32_t>(list, j * 4u);
        h2::callThis<uint32_t>(0x005BCC50, PP(item), P(G));
        h2::callThis<uint32_t>(0x005C2BE0, F);
        h2::callThis<uint32_t>(0x005BCED0, PP(item), P(F), P(G));
        const uint32_t r = ZTreeGroup_vf202_CallEE4(h2::resolveCall(0x005C4D00), P(E), P(H), P(extent), P(F), P(G), item + 0x40u);
        if ((r & 0xFFu) == 0u) {
            h2::wr<uint32_t>(list, j * 4u, h2::rd<uint32_t>(PP(last), 0));
            --j;
            --n;
            last -= 4u;
        }
        ++j;
    } while (j != n);
    return n;
}

} // namespace h2::impl
