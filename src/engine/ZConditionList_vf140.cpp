// ZConditionList vtable slot 140 -- 0x0046C0E0 -- rebuild the record array at [0x28] (mode [0x20] == 1): free every old record, then for every list entry's geometry and
// each of its children (that does not have property 0x100001) allocate a 0x98-byte record, append it to the array (doubling it when full), store the child's resolved
// reference at +0x90, take its world position, and pair it with every OTHER entry's children (helper calls on vectors and two strings per pair).
//
//   uint32_t __thiscall ZConditionList_vf140(ZConditionList* this);          // plain RET; EAX: see below
//   [0x28] -> array {data, cap, count};  [0x18] -> entry list (virtual iterator, 12-byte cookie);  g = GeomRefToPtr(item) (child list: first [g+8], next g.vf21(&c))
//
//   if ([0x20] != 1) return fs:[0];                                          // EAX still holds the old exception-chain head the prologue loaded
//   a = [0x28];  if (a->count) do { n = a->count - 1; a->count = n; free(a->data[n]); a = [0x28]; } while (a->count);   // free = cdecl 0x004029D0
//   if (![0x18]) return a;
//   [0x18].vf18(&I1);  item = [0x18].vf20(&I1);  if (!I1[0]) return item;
//   do { g = callThis(0x00424330, sys[0x98], item);  c = [g+8];
//        while (c) {
//          if (!(callThis(0x005BDB40, c, 0x100001) & 0xFF)) {
//            p = cdecl 0x004DFA10(0x98);  if (p) zero p[0..0x90);
//            a = [0x28];  if (!(a->count < a->cap)) { old = a->data; k = 2*a->cap; a->data = alloc(k*4); copy old[i] for i < a->cap (re-read); free(old); a->cap = k; }
//            a->data[a->count] = p;  a->count++;
//            p[0x90] = callThis(0x00424300, sys[0x98], c);                       // p == 0 crashes the original as well
//            V1 = 0;  callThis(0x005BD700, c, &V1);  callThis(0x005BD0E0, c, &M1, &V1);
//            if ([0x18]) { [0x18].vf18(&I2);
//              for (item2 = [0x18].vf20(&I2); I2[0]; item2 = [0x18].vf20(&I2)) {
//                g2 = callThis(0x00424330, sys[0x98], item2);
//                for (d = [g2+8]; d; g2.vf21(&d))
//                  if (!fastcall 0x005B22E0(callThis(0x005BDED0, d), &g_6869C4) && !(callThis(0x005BDB40, d, 0x100001) & 0xFF) && d != c) {
//                    V2 = 0; callThis(0x005BD700, d, &V2); callThis(0x005BD5D0, c, &V2);  V3 = 0; callThis(0x005BD700, d, &V3);
//                    D = V3 - V1 (x87, dead store);  callThis(0x005B3060, callThis(0x005BDE90, c, &S1, 1));  callThis(0x005B3060, callThis(0x005BDE90, d, &S2, 1));
//                    ~S2 (0x005B28D0);  ~S1; } } } }
//          g.vf21(&c);
//        }
//        item = [0x18].vf20(&I1);
//   } while (I1[0]);
//   return item;
//
// EAX AT THE RETs: (1) [0x20] != 1: the prologue's `mov eax,fs:[0]` is the only EAX write: the caller's exception-chain head, read here with __readfsdword(0) (this function
// installs no exception frame of its own); (2) the array pointer [0x28] as last loaded; (3) the result of the last list vf20 (list class 0x0063B530: 0x005AE2D0 -> 0x005AE2F0, writes
// all of EAX on every path). sys = g_pSysInterface (0x006A8C64), re-read before every use like the original.
// Not reproduced: the MSVC 6 exception frame and its state byte; the dead branch 0x0046C132..0x0046C13F (count re-read as 0 right after it was tested non-zero: calls the
// global assert hook 0x006A8C88 or INT3 and then frees through an uninitialised local) -- unreachable, see the test.
// Frame (R2): `sub esp,0x388`, mirrored by Frame below (S1 has the room up to the saved fs:[0]: 0x280 bytes). x87: the dead V3 - V1 is the original's FLD/FSUB/FSTP sequence.
// Verified in the function lab (tests/lab/ZConditionList_vf140.cpp). Not hooked into the game.
#include <intrin.h>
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
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }

struct ZConditionList_vf140_Frame {     // offsets: the original's esp after `push edi` (before the two later pushes)
    uint32_t c;                         // 0x08 child of g
    uint32_t d;                         // 0x0C child of g2
    uint32_t V1[3];                     // 0x10
    uint32_t V3[3];                     // 0x1C
    uint32_t tD;                        // 0x28 temp (&D)
    uint32_t I1[3];                     // 0x2C outer list cookie
    uint32_t g;                         // 0x38
    uint32_t V2[3];                     // 0x3C
    uint32_t I2[3];                     // 0x48 inner list cookie
    uint32_t t3, t1, self;              // 0x54 (&V3), 0x58 (&V1), 0x5C this
    uint32_t D[3];                      // 0x60
    uint32_t M1[9];                     // 0x6C
    uint8_t  S2[0x80];                  // 0x90
    uint8_t  S1[0x280];                 // 0x110 .. 0x390
};
static_assert(sizeof(ZConditionList_vf140_Frame) == 0x388, "the original's frame");

void ZConditionList_vf140_Sub(uint32_t* dst, const uint32_t* a, const uint32_t* b) {    // dst = a - b (three floats), as 0x0046C3BA..0x0046C3D1
    __asm {
        mov  ecx, dst
        mov  edx, a
        mov  eax, b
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
} // namespace

uint32_t __fastcall ZConditionList_vf140(void* self, void* /*edx*/) {
    const uint32_t chainHead = __readfsdword(0);
    if (rd<uint32_t>(self, 0x20) != 1u) return chainHead;
    ZConditionList_vf140_Frame f;
    f.self = A(self);
    void* a = rdp(self, 0x28);
    if (rd<uint32_t>(a, 8) != 0) {
        do {
            const uint32_t n = rd<uint32_t>(a, 8) - 1u;
            wr<uint32_t>(a, 8, n);
            const uint8_t* const slot = static_cast<const uint8_t*>(rdp(a, 0)) + 4u * n;
            h2::callCdecl<uint32_t>(0x004029D0, rd<uint32_t>(slot, 0));
            a = rdp(self, 0x28);
        } while (rd<uint32_t>(a, 8) != 0);
    }
    void* const list = rdp(self, 0x18);
    if (list == nullptr) return A(a);
    h2::vcall<uint32_t>(list, 18, f.I1);
    uint32_t item = h2::vcall<uint32_t>(rdp(self, 0x18), 20, f.I1);
    if (f.I1[0] == 0) return item;
    do {
        void* const g = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), item);
        f.c = rd<uint32_t>(g, 8);
        f.g = A(g);
        while (f.c != 0) {
            if ((h2::callThis<uint32_t>(0x005BDB40, P(f.c), 0x100001u) & 0xFFu) == 0) {
                uint8_t* const p = h2::callCdecl<uint8_t*>(0x004DFA10, 0x98u);
                if (p != nullptr)
                    for (uint32_t k = 0; k < 12; ++k) { wr<uint32_t>(p, 12 * k, 0u); wr<uint32_t>(p, 12 * k + 4, 0u); wr<uint32_t>(p, 12 * k + 8, 0u); }
                void* const arr = rdp(self, 0x28);
                const uint32_t cap = rd<uint32_t>(arr, 4);
                if (!(rd<uint32_t>(arr, 8) < cap)) {
                    const uint8_t* const old = static_cast<const uint8_t*>(rdp(arr, 0));
                    const uint32_t k2 = cap + cap;
                    const uint32_t np = h2::callCdecl<uint32_t>(0x004DFA10, k2 * 4u);
                    const uint32_t n = rd<uint32_t>(arr, 4);
                    wr<uint32_t>(arr, 0, np);
                    if (n != 0) {
                        uint32_t i = 0;
                        do {
                            uint8_t* const dst = static_cast<uint8_t*>(rdp(arr, 0));
                            wr<uint32_t>(dst, 4 * i, rd<uint32_t>(old, 4 * i));
                            ++i;
                        } while (i < rd<uint32_t>(arr, 4));
                    }
                    h2::callCdecl<uint32_t>(0x004029D0, A(old));
                    wr<uint32_t>(arr, 4, k2);
                }
                const uint32_t cnt = rd<uint32_t>(arr, 8);
                wr<uint32_t>(rdp(arr, 0), 4 * cnt, A(p));
                wr<uint32_t>(arr, 8, rd<uint32_t>(arr, 8) + 1u);
                const uint32_t cc = f.c;
                const uint32_t ref = h2::callThis<uint32_t>(0x00424300, rdp(h2::gp(0x006A8C64), 0x98), cc);
                wr<uint32_t>(p, 0x90, ref);
                f.V1[0] = 0; f.V1[1] = 0; f.V1[2] = 0;
                h2::callThis<uint32_t>(0x005BD700, P(f.c), f.V1);
                h2::callThis<uint32_t>(0x005BD0E0, P(f.c), f.M1, f.V1);
                void* const list2 = rdp(self, 0x18);
                if (list2 != nullptr) {
                    h2::vcall<uint32_t>(list2, 18, f.I2);
                    uint32_t item2 = h2::vcall<uint32_t>(rdp(self, 0x18), 20, f.I2);
                    while (f.I2[0] != 0) {
                        void* const g2 = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), item2);
                        f.d = rd<uint32_t>(g2, 8);
                        while (f.d != 0) {
                            const uint32_t name = h2::callThis<uint32_t>(0x005BDED0, P(f.d));
                            const uint32_t hit = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, const void*)>(h2::resolveCall(0x005B22E0))(name, h2::gaddr(0x006869C4));
                            if (hit == 0 && (h2::callThis<uint32_t>(0x005BDB40, P(f.d), 0x100001u) & 0xFFu) == 0 && f.d != f.c) {
                                f.V2[0] = 0; f.V2[1] = 0; f.V2[2] = 0;
                                h2::callThis<uint32_t>(0x005BD700, P(f.d), f.V2);
                                h2::callThis<uint32_t>(0x005BD5D0, P(f.c), f.V2);
                                f.V3[0] = 0; f.V3[1] = 0; f.V3[2] = 0;
                                h2::callThis<uint32_t>(0x005BD700, P(f.d), f.V3);
                                f.t1 = A(f.V1); f.t3 = A(f.V3); f.tD = A(f.D);
                                ZConditionList_vf140_Sub(f.D, f.V3, f.V1);
                                const uint32_t s1 = h2::callThis<uint32_t>(0x005BDE90, P(f.c), f.S1, 1u);
                                h2::callThis<uint32_t>(0x005B3060, P(s1));
                                const uint32_t s2 = h2::callThis<uint32_t>(0x005BDE90, P(f.d), f.S2, 1u);
                                h2::callThis<uint32_t>(0x005B3060, P(s2));
                                h2::callThis<uint32_t>(0x005B28D0, f.S2);
                                h2::callThis<uint32_t>(0x005B28D0, f.S1);
                            }
                            h2::vcall<uint32_t>(g2, 21, &f.d);
                        }
                        item2 = h2::vcall<uint32_t>(rdp(self, 0x18), 20, f.I2);
                    }
                }
            }
            h2::vcall<uint32_t>(P(f.g), 21, &f.c);
        }
        item = h2::vcall<uint32_t>(rdp(self, 0x18), 20, f.I1);
    } while (f.I1[0] != 0);
    return item;
}

} // namespace h2::impl
