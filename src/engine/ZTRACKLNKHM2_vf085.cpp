// ZTRACKLNKHM2 vtable slot 85 -- 0x00509BC0 -- per-frame update of the tracking link (unless flag 0x7A4 bit 0): follow the linked geometry [0x762] (pick the nearest of the four
// track points 0xA/0xB/0xE/0xF once, then hand over through the scene COM "...0x00684EB4" object), finish a pending item hand-off (vf337 / vf311 path), or once drop onto the
// ground found by a ray 200 units down (flag 0x7A3 bit 1); always ends with 0x00464B20.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf085(ZTRACKLNKHM2* this);              // plain RET; EAX: the caller's EAX (first exit) or 0x00464B20's result
//   G = g_pSysInterface[0x98] (re-read for every call);  T = [0x6C] (track helper)
//
//   if (byte[0x7A4] & 1) return entryEax;
//   if (ref = [0x762]) {
//     g = callThis(0x00424330, G, ref);
//     if (!g) this.vf407();
//     else {
//       if ((int)[0x766] >= 0) g.vf221([0x766], &V); else V = 0;   g.vf34(&V);
//       if (this.vf203(1, 0, 1) & 0xFF) {
//         if (![0x76A]) { best = 1e6f; be = 0; for (e in {0xA, 0xB, 0xE, 0xF}) if (callThis(0x00613980, T, &W, e) & 0xFF) { d = fastcall 0x005C1E00(&W, &V) (ST0); if (d < best) { best = d; be = e; } }  [0x76A] = be; }
//         if (!(w = [0x76A]) || !callThis(0x00613950, T, w, &V)) {                 // 0x00613950: EAX = w at the call
//           this.vf407();  com = callThis(0x00422270, G);  r = 0;  com.vf34(&g_684EB4, &r);  callThis(0x00424330, G, r).vf344(0);   // no null check (as the original)
//         } } } }
//   if ((byte[0x7A3] & 0x20) && !this.vf337() && !(callThis(0x00613840, T) & 0xFF)) { byte[0x7A3] &= 0xDF; this.vf414(); }
//   if (this.vf337()) {
//     o = this.vf311();  if (o) { x = o.vf203(); if (x.vf193() & 0xFF) {
//         if (!o.vf206()) { this.vf303(o); return callThis(0x00464B20, this); }
//         if (!(o.vf204() & 0xFF)) { this.vf304(o); return callThis(0x00464B20, this); } } }
//   } else if (!(byte[0x7A3] & 2)) {
//     com = callThis(0x00422270, G);  r = 0;  com.vf34(&g_685B34, &r);
//     if ((h = callThis(0x00424330, G, r)) && !(callThis(0x00613840, T) & 0xFF)) {
//       callThis(0x005C5CC0, &R);  R.from = 0;  this.vf34(&R);  R.from.y += c(0x00641A60);  R.dir = (0, -200, 0);
//       if (E.vf177(&R, 0, 1, -1, 1, 0) & 0xFF) callThis(0x0044DEC0, h, &R, 0, 80.0f);              // E = G[0xAD8]
//       byte[0x7A3] |= 2; } }
//   return callThis(0x00464B20, this);
//
// Callee-EAX: 0x00464B20 does not depend on its entry EAX (its first call 0x005BF190 starts with `mov eax,[esi+0x3C]`), so its result is returned as is. o is whatever vf311
// returns (any class): o.vf203 (x, dereferenced), x.vf193 (AL), o.vf206 (tested), o.vf204 (AL) are called through naked thunks with the EAX the original has at each call (o, x, o's
// vtable pointer twice: `mov eax,[edi]`); E.vf177 with EAX = E's vtable pointer; 0x00613950 (a tail jump into 0x00614C00) with EAX = w. this's own slots are ZTRACKLNKHM2's (no subclasses):
// vf337 = 0x00465500 and vf311 = 0x00481080 write all of EAX, vf203 = 0x0046A610 sets AL.
// x87: the distance compare is the original's FCOM / FNSTSW / FSTP on 0x005C1E00's ST0 (naked helper); R.from.y += c is FLD / FADD / FSTP.
// Frame (R2): `sub esp,0xA0`: L4, best, V, the 4-entry point table, W, and the 0x70-byte ray R up to the frame end, mirrored by Frame below.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf085.cpp). Not hooked into the game.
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

struct ZTRACKLNKHM2_vf085_Frame {       // offsets: the original's esp after `push esi`
    uint32_t pad;                       // 0x00
    uint32_t L4;                        // 0x04 best point / COM out value
    uint32_t best;                      // 0x08 best distance (float)
    uint32_t V[3];                      // 0x0C
    uint32_t tbl[4];                    // 0x18
    uint32_t W[3];                      // 0x28
    uint8_t  R[0x70];                   // 0x34 .. 0xA4
};
static_assert(sizeof(ZTRACKLNKHM2_vf085_Frame) == 0xA4, "frame");

// mov ecx, ecxv ; mov eax, eaxIn ; call fn   (no stack arguments)
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf085_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf085_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf085_CallEax6(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                                                                  uint32_t e, uint32_t f) {
    __asm {
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        mov  edx, [esp + 28]
        mov  ecx, [esp + 32]
        mov  eax, [esp + 36]
        call edx
        ret  36
    }
}
// d = fastcall fn(ECX = w, EDX = v) in ST0;  FCOM [best]; FNSTSW AX; TEST AH,5; JP -> FSTP ST0 (returns 0)  else FSTP [best] (returns 1)   (0x00509CB6 .. 0x00509CD0)
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf085_Dist(uintptr_t fn, void* w, void* v, void* best) {
    __asm {
        mov   ecx, [esp + 8]
        mov   edx, [esp + 12]
        call  dword ptr [esp + 4]
        mov   ecx, [esp + 16]
        fcom  dword ptr [ecx]
        fnstsw ax
        test  ah, 5
        jp    LNO
        fstp  dword ptr [ecx]
        mov   eax, 1
        ret   16
    LNO:
        _emit 0xDD
        _emit 0xD8                      // fstp st(0)
        xor   eax, eax
        ret   16
    }
}
// *y = (float)(*y + [0x00641A60])
__declspec(naked) void __fastcall ZTRACKLNKHM2_vf085_AddY(void* /*y*/) {
    __asm {
        fld   dword ptr [ecx]
        fadd  dword ptr ds:[641A60h]
        fstp  dword ptr [ecx]
        ret
    }
}
inline uintptr_t Slot(const void* obj, unsigned s) { return static_cast<uintptr_t>(rd<uint32_t>(rdp(obj, 0), 4 * s)); }
inline void* Gobj() { return rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf085(void* self, uint32_t entryEax) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    if ((rd<uint8_t>(self, 0x7A4) & 1u) != 0) return entryEax;
    ZTRACKLNKHM2_vf085_Frame f;
    const uint32_t ref = rd<uint32_t>(self, 0x762);
    if (ref != 0) {
        void* const g = h2::callThis<void*>(0x00424330, Gobj(), ref);
        if (g == nullptr) {
            h2::vcall<uint32_t>(self, 407);
        } else {
            const int32_t idx = rd<int32_t>(self, 0x766);
            if (idx >= 0) {
                h2::vcall<uint32_t>(g, 221, static_cast<uint32_t>(idx), f.V);
            } else {
                f.V[2] = 0; f.V[1] = 0; f.V[0] = 0;
            }
            h2::vcall<uint32_t>(g, 34, f.V);
            if ((h2::vcall<uint32_t>(self, 203, 1u, 0u, 1u) & 0xFFu) != 0) {
                f.tbl[0] = 0xA; f.tbl[1] = 0xB; f.tbl[2] = 0xE; f.tbl[3] = 0xF;
                if (rd<uint32_t>(self, 0x76A) == 0) {
                    f.best = 0x49742400u;               // 1e6f
                    f.L4 = 0;
                    for (int k = 0; k < 4; ++k) {
                        const uint32_t e = f.tbl[k];
                        if ((h2::callThis<uint32_t>(0x00613980, rdp(self, 0x6C), f.W, e) & 0xFFu) != 0)
                            if (ZTRACKLNKHM2_vf085_Dist(h2::resolveCall(0x005C1E00), f.W, f.V, &f.best)) f.L4 = e;
                    }
                    wr<uint32_t>(self, 0x76A, f.L4);
                }
                const uint32_t w = rd<uint32_t>(self, 0x76A);
                bool handOver = true;
                if (w != 0) {
                    void* const t = rdp(self, 0x6C);
                    handOver = ZTRACKLNKHM2_vf085_CallEax2(h2::resolveCall(0x00613950), A(t), w, w, A(f.V)) == 0;
                }
                if (handOver) {
                    h2::vcall<uint32_t>(self, 407);
                    void* const com = h2::callThis<void*>(0x00422270, Gobj());
                    f.L4 = 0;
                    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00684EB4), &f.L4);
                    const uint32_t r = f.L4;
                    void* const h = h2::callThis<void*>(0x00424330, Gobj(), r);
                    h2::vcall<uint32_t>(h, 344, 0u);
                }
            }
        }
    }
    if ((rd<uint8_t>(self, 0x7A3) & 0x20u) != 0 && h2::vcall<uint32_t>(self, 337) == 0 &&
        (h2::callThis<uint32_t>(0x00613840, rdp(self, 0x6C)) & 0xFFu) == 0) {
        wr<uint8_t>(self, 0x7A3, rd<uint8_t>(self, 0x7A3) & 0xDFu);
        h2::vcall<uint32_t>(self, 414);
    }
    if (h2::vcall<uint32_t>(self, 337) != 0) {
        const uint32_t o = h2::vcall<uint32_t>(self, 311);
        if (o != 0) {
            const uint32_t x = ZTRACKLNKHM2_vf085_CallEax0(Slot(P(o), 203), o, o);
            const uint32_t okx = ZTRACKLNKHM2_vf085_CallEax0(Slot(P(x), 193), x, x);
            if ((okx & 0xFFu) != 0) {
                const uint32_t y = ZTRACKLNKHM2_vf085_CallEax0(Slot(P(o), 206), o, rd<uint32_t>(P(o), 0));
                if (y == 0) {
                    h2::vcall<uint32_t>(self, 303, o);
                    return h2::callThis<uint32_t>(0x00464B20, self);
                }
                const uint32_t z = ZTRACKLNKHM2_vf085_CallEax0(Slot(P(o), 204), o, rd<uint32_t>(P(o), 0));
                if ((z & 0xFFu) == 0) {
                    h2::vcall<uint32_t>(self, 304, o);
                    return h2::callThis<uint32_t>(0x00464B20, self);
                }
            }
        }
    } else if ((rd<uint8_t>(self, 0x7A3) & 2u) == 0) {
        void* const com = h2::callThis<void*>(0x00422270, Gobj());
        f.L4 = 0;
        h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00685B34), &f.L4);
        const uint32_t r = f.L4;
        void* const h = h2::callThis<void*>(0x00424330, Gobj(), r);
        if (h != nullptr && (h2::callThis<uint32_t>(0x00613840, rdp(self, 0x6C)) & 0xFFu) == 0) {
            h2::callThis<uint32_t>(0x005C5CC0, f.R);
            uint32_t* const from = reinterpret_cast<uint32_t*>(f.R);
            from[2] = 0; from[1] = 0; from[0] = 0;
            h2::vcall<uint32_t>(self, 34, f.R);
            ZTRACKLNKHM2_vf085_AddY(from + 1);
            from[3] = 0; from[4] = 0xC3480000u; from[5] = 0;             // dir = (0, -200, 0)
            void* const e = rdp(Gobj(), 0xAD8);
            const uint32_t evt = rd<uint32_t>(e, 0);
            const uint32_t hit = ZTRACKLNKHM2_vf085_CallEax6(static_cast<uintptr_t>(rd<uint32_t>(P(evt), 4 * 177)), A(e), evt, A(f.R), 0u, 1u, 0xFFFFFFFFu, 1u, 0u);
            if ((hit & 0xFFu) != 0) h2::callThis<uint32_t>(0x0044DEC0, h, f.R, 0u, 0x42A00000u);
            wr<uint8_t>(self, 0x7A3, rd<uint8_t>(self, 0x7A3) | 2u);
        }
    }
    (void)b;
    return h2::callThis<uint32_t>(0x00464B20, self);
}

} // namespace h2::impl
