// ZGEOM vtable slot 1 -- 0x0043C1A0 -- copy the list hanging off another object (a1) into a freshly allocated list of this object: for every source item allocate a node in the new
// list, copy the item's fields, scale a global tick count by a constant and release / recurse into the item's own sub-list.
//
//   uint32_t __thiscall ZGEOM_vf001(ZGEOM* this, ZGEOM* a1);        // RET 4; EAX = see below.  (MSVC SEH frame `push -1; push 0x62C447; fs:[0]`: not observable, not reproduced)
//
// e1 = [this+0x10];  if (!e1) return 0;                                     (EAX = 0)
// [e1+0x14] = 0;
// e2 = [a1+0x10];    if (!e2) return 0;                                     (EAX = 0)
// A = [0x006A8C58];                                                         (g_pSysMem, a POINTER global: read ONCE here; every later use re-reads the global)
// [[this+0x10]+0x14] = A->vf2(0x1C);                                        `call [eax+8]` (slot 2, 1 stack arg), EAX at the call = A's vtable pointer; the result is stored (RE-reading [this+0x10])
// d0 = [[this+0x10]+0x14] (re-read);  if (d0) 0x005ADE50(ECX = d0, 4, 5);   (__thiscall RET 8, the list constructor, vtable 0x63B530; result ignored)
// e2' = [a1+0x10];  S = [e2'+0x14];  if (!S) return e2';                    (EAX = [a1+0x10], the non-zero pointer just loaded)
// S->vf18(&b1);                                                             `call [edx+0x48]` (slot 18: iterator reset, writes 12 bytes), result ignored
// S' = [[a1+0x10]+0x14] (re-read);  edi = S'->vf21(&b1);                    `call [edx+0x54]` (slot 21: next item pointer or 0), EAX at the call = &b1 (the local's address)
// if (!edi) return 0;                                                       (EAX = edi = 0)
// do {                                                                      (loop head 0x43C250; entered with the item in EDI)
//     D = [[this+0x10]+0x14];  node = D->vf1(1);                            `call [edx+4]` (slot 1, 1 stack arg), EAX at the call = edi (the item); node (ESI) is used below
//     [node+0xC] = [edi+0x10];  [node+0x10] = [edi+0x14];
//     [node+4]   = (float)( (int)[[0x006A8C64]+0x38] * [0x0063B854] );      FILD dword; FMUL m32; FSTP m32 (x87, register precision then rounded to float on the store)
//     [node+0]   = [edi+4];  ecx = [edi+0xC];  eax = [node+0xC];  [node+8] = ecx;
//     g = [0x006A8C58];  g->vf45(eax);                                      `call [edx+0xB4]` (1 arg = the value of [node+0xC] read before the store of [node+8]); result ignored
//     g = [0x006A8C58];  g->vf45([node+0x10]);                              (global and [node+0x10] RE-read)
//     il = [node+0x10];                                                     (re-read)
//     if (il) {
//         il->vf18(&b2);                                                    `call [edx+0x48]` (12 bytes written)
//         il = [node+0x10] (re-read);  r = il->vf20(&b2);                   `call [edx+0x50]` (slot 20), EAX at the call = &b2
//         if (b2[0] != 0) for (;;) {                                        (the dword the callee wrote at [esp+0x14], read AFTER the call)
//             if (r) { g = [0x006A8C58]; vt = [g];                          (vtable read BEFORE the next call, kept in EDI)
//                      x = 0x0040D7D0(ECX = r);                             (__thiscall RET 0: a 18-bit-index/generation lookup in g's tables, EAX = full 32 bit value on every path)
//                      g2 = [0x006A8C58] (re-read);  vt[45](g2, x); }       (`call [edi+0xB4]`, ECX = the re-read global, result ignored)
//             il = [node+0x10] (re-read);  r = il->vf20(&b2);  if (b2[0] == 0) break;
//         }
//     }
//     S'' = [[a1+0x10]+0x14] (a1 from the stack argument: ESI is the node now);  edi = S''->vf21(&b1);   `call [eax+0x54]`, EAX at the call = S'' vtable pointer
// } while (edi != 0);
// return 0;                                                                 (EAX = edi = 0 on that exit)
//
// EAX AT THE RET: 0 on every exit except `S == 0` (EAX = [a1+0x10]). Callee-EAX: the results of slot 2, 1, 20 and 21 reach EAX bits that the callees may leave untouched if they wrote only AL
// (receivers are loaded pointers: any class, though the lists are constructed by 0x5ADE50 = vtable 0x63B530 whose slots 1/18/20/21 = 0x5ADEC0 / 0x5AE270 / 0x5AE2D0 / 0x5AE2F0 write EAX on every path,
// and g_pSysMem's slot 2 is an allocator); to be faithful each of those four calls goes through a naked thunk that loads ECX and EAX exactly like the original (EAX = the value listed above).
// The lab's mock of slot 21 / 20 returns its entry EAX when that is a valid object (a vtable block, an item block): see the test. The vtable pointers are read at the instruction where the original
// reads them (`mov edx,[ecx]` / `mov eax,[ecx]`).
// LOCALS (R2): the original's frame holds b2 (E-0x24, 12 bytes) directly below b1 (E-0x18, 12 bytes) directly below the SEH node: the two 12-byte iterator buffers are declared adjacent, b2 first; each
// iterator callee writes 3 dwords (the lab mocks write all 12 bytes).
// Unchecked by the lab: the real list / pool callees (mocked); the SEH unwind (a fault inside a callee would run the original's cleanup funclet); the path where the allocator returns 0 (the original then
// dereferences a null D one instruction later: page 0 cannot be mapped); registers other than ECX/EAX at the virtual calls (EDX = the vtable pointer in the original).
// Verified in the function lab (tests/lab/ZGEOM_vf001.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn  -- __thiscall callee with ONE stack argument (RET 4)
__declspec(naked) uint32_t __stdcall ZGEOM_vf001_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// FILD dword [n] ; FMUL m32 [0x63B854] ; FSTP m32 : the float bits stored by the original
__declspec(naked) uint32_t __stdcall ZGEOM_vf001_Scale(uint32_t n) {
    __asm {
        fild  dword ptr [esp + 4]
        fmul  dword ptr ds:[0x0063B854]
        fstp  dword ptr [esp + 4]
        mov   eax, [esp + 4]
        ret   4
    }
}
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptrOf(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uintptr_t fnAt(uint32_t vt, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(ptrOf(vt), slot * 4)); }
} // namespace

uint32_t __fastcall ZGEOM_vf001(void* self, void* /*edx*/, void* a1) {
    struct Frame { uint32_t b2[3]; uint32_t b1[3]; } fr;       // E-0x24 (b2), E-0x18 (b1)
    void* const e1 = h2::rdp(self, 0x10);
    if (e1 == nullptr) return 0u;
    h2::wr<uint32_t>(e1, 0x14, 0u);
    if (h2::rdp(a1, 0x10) == nullptr) return 0u;
    void* const ap = h2::gp(0x006A8C58);
    const uint32_t avt = h2::rd<uint32_t>(ap, 0);
    const uint32_t r0 = ZGEOM_vf001_CallEax1(fnAt(avt, 2), bitsOf(ap), avt, 0x1Cu);
    h2::wr<uint32_t>(h2::rdp(self, 0x10), 0x14, r0);
    void* const d0 = h2::rdp(h2::rdp(self, 0x10), 0x14);
    if (d0 != nullptr) h2::callThis<uint32_t>(0x005ADE50, d0, 4u, 5u);
    void* const e2 = h2::rdp(a1, 0x10);
    void* s = h2::rdp(e2, 0x14);
    if (s == nullptr) return bitsOf(e2);
    h2::vcall<uint32_t>(s, 18, static_cast<void*>(fr.b1));
    s = h2::rdp(h2::rdp(a1, 0x10), 0x14);
    uint32_t edi = ZGEOM_vf001_CallEax1(fnAt(h2::rd<uint32_t>(s, 0), 21), bitsOf(s), bitsOf(fr.b1), bitsOf(fr.b1));
    if (edi == 0u) return 0u;
    for (;;) {
        void* const d = h2::rdp(h2::rdp(self, 0x10), 0x14);
        void* const node = ptrOf(ZGEOM_vf001_CallEax1(fnAt(h2::rd<uint32_t>(d, 0), 1), bitsOf(d), edi, 1u));
        void* const item = ptrOf(edi);
        h2::wr<uint32_t>(node, 0xC, h2::rd<uint32_t>(item, 0x10));
        h2::wr<uint32_t>(node, 0x10, h2::rd<uint32_t>(item, 0x14));
        h2::wr<uint32_t>(node, 0x4, ZGEOM_vf001_Scale(h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38)));
        h2::wr<uint32_t>(node, 0x0, h2::rd<uint32_t>(item, 0x4));
        const uint32_t ecxv = h2::rd<uint32_t>(item, 0xC);
        const uint32_t eaxv = h2::rd<uint32_t>(node, 0xC);
        h2::wr<uint32_t>(node, 0x8, ecxv);
        h2::vcall<uint32_t>(h2::gp(0x006A8C58), 45, eaxv);
        {
            void* const g2 = h2::gp(0x006A8C58);
            const uint32_t v2 = h2::rd<uint32_t>(node, 0x10);
            h2::vcall<uint32_t>(g2, 45, v2);
        }
        void* il = h2::rdp(node, 0x10);
        if (il != nullptr) {
            h2::vcall<uint32_t>(il, 18, static_cast<void*>(fr.b2));
            il = h2::rdp(node, 0x10);
            uint32_t r = ZGEOM_vf001_CallEax1(fnAt(h2::rd<uint32_t>(il, 0), 20), bitsOf(il), bitsOf(fr.b2), bitsOf(fr.b2));
            if (*reinterpret_cast<volatile uint32_t*>(fr.b2) != 0u) {
                for (;;) {
                    if (r != 0u) {
                        void* const g3 = h2::gp(0x006A8C58);
                        const uint32_t vt = h2::rd<uint32_t>(g3, 0);                           // mov edi,[ecx]: BEFORE the 0x40D7D0 call
                        const uint32_t x = h2::callThis<uint32_t>(0x0040D7D0, ptrOf(r));
                        void* const g4 = h2::gp(0x006A8C58);                                 // re-read after the call
                        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(fnAt(vt, 45))(g4, x);
                    }
                    il = h2::rdp(node, 0x10);
                    r = ZGEOM_vf001_CallEax1(fnAt(h2::rd<uint32_t>(il, 0), 20), bitsOf(il), bitsOf(fr.b2), bitsOf(fr.b2));
                    if (*reinterpret_cast<volatile uint32_t*>(fr.b2) == 0u) break;
                }
            }
        }
        s = h2::rdp(h2::rdp(a1, 0x10), 0x14);
        const uint32_t svt = h2::rd<uint32_t>(s, 0);
        edi = ZGEOM_vf001_CallEax1(fnAt(svt, 21), bitsOf(s), svt, bitsOf(fr.b1));
        if (edi == 0u) return 0u;
    }
}

} // namespace h2::impl
