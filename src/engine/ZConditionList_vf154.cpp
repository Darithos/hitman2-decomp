// ZConditionList vtable slot 154 -- 0x0046BD50 -- pick, among the entries of the list at this+0x18, the reference whose object is the nearest one (350 < dist < 2000) that passes a size test.
//
//   uint32_t __thiscall ZConditionList_vf154(ZConditionList* this, uint32_t ref);     // RET 4; EAX = the chosen entry's reference id (dword [node+0]) or 0
//
// base = GeomRefToPtr(g_pSysInterface->0x98, ref);  if (!base) return 0;                           // 0x00424330, __thiscall (ECX = sys->0x98), 1 stack arg; EBP = result = 0
// va[3] = {0,0,0};  base.vf34(va);                                                                  // vtable +0x88, 1 stack arg (12-byte out vec3)
// lst = this->0x18;  if (!lst) return 0;   best = 0x7E967699 (float bits, ~1.57e38);
// lst.vf18(it);  node = this->0x18.vf21(it);                                                        // +0x48 / +0x54: iterator init / next, `it` = 8 bytes (2 dwords)
// while (node) {
//     obj = GeomRefToPtr(g_pSysInterface->0x98 (RE-READ), node[0]);
//     if (obj) {
//         vb[3] = {0,0,0};  obj.vf34(vb);  vb -= va;                                                // FLD/FSUB/FSTP per component
//         dist = (float)sqrt(vb.z*vb.z + vb.y*vb.y + vb.x*vb.x);                                    // x87 chain in __asm (live precision)
//         f = base.vf96(node[0]);                                                                   // vtable +0x180, 1 stack arg, float in ST0
//         if (|f| < 135.0f && dist > 350.0f && dist < 2000.0f && dist < best) { result = node[0]; best = dist; }
//     }
//     node = this->0x18.vf21(it);                                                                   // this->0x18 re-read before every call
// }
// return result;                                                                                     // EBP (0 unless a candidate won): a loaded dword, full EAX
// The compares are FCOMP + `test ah,5/0x41` + jp/jnz: NaN is never a "less/greater" (reproduced with C++ float compares, which are exact for float inputs).
// Frame (sub esp,0x2C): best(E-0x2C) tmp(E-0x28) vb[3](E-0x24) va[3](E-0x18) it[2](E-0xC): one contiguous struct so the callees get the same room as in the original.
// Callee EAX: 0x00424330 (-> 0x00428470) and 0x004283E0-style thunks write EAX on every path; the loaded result is not a callee's EAX.
// Global read: 0x006A8C64 (pointer, 2 reads). .rdata constants 0x648100 (2000.0), 0x648104 (350.0), 0x648108 (135.0).
// Verified in the function lab (tests/lab/ZConditionList_vf154.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// dst[i] = a[i] - b[i]   (0x0046BE23..0x0046BE42, dst == a)
__declspec(noinline) void ZCL154_SubVec(float* dst, const float* a, const float* b) {
    __asm {
        mov  ecx, a
        mov  edx, b
        mov  eax, dst
        fld  dword ptr [ecx]
        fsub dword ptr [edx]
        fld  dword ptr [ecx + 4]
        fsub dword ptr [edx + 4]
        fld  dword ptr [ecx + 8]
        fsub dword ptr [edx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
    }
}
// *out = (float)sqrt(v.z*v.z + v.y*v.y + v.x*v.x)   (0x0046BE45..0x0046BE6A, the vf96 call sits in the middle of the original but does not touch these registers' values)
__declspec(noinline) void ZCL154_Len(float* out, const float* v) {
    __asm {
        mov  ecx, v
        mov  edx, out
        fld  dword ptr [ecx + 8]
        fmul dword ptr [ecx + 8]
        fld  dword ptr [ecx + 4]
        fmul dword ptr [ecx + 4]
        faddp st(1), st(0)
        fld  dword ptr [ecx]
        fmul dword ptr [ecx]
        faddp st(1), st(0)
        fsqrt
        fstp dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall ZConditionList_vf154(void* self, void* /*edx*/, uint32_t ref) {
    struct Frame {
        uint32_t best;
        uint32_t tmp;
        float vb[3];
        float va[3];
        // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
        uint32_t it[3];
    } L;
    void* base = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), ref);
    uint32_t result = 0;
    if (!base) return result;
    L.va[0] = 0; L.va[1] = 0; L.va[2] = 0;
    h2::vcall<uint32_t>(base, 34, (void*)L.va);
    if (!rdp(self, 0x18)) return result;
    L.best = 0x7E967699u;
    h2::vcall<uint32_t>(rdp(self, 0x18), 18, (void*)L.it);
    void* node = h2::vcall<void*>(rdp(self, 0x18), 21, (void*)L.it);
    while (node) {
        void* obj = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), rd<uint32_t>(node, 0));
        if (obj) {
            L.vb[0] = 0; L.vb[1] = 0; L.vb[2] = 0;
            h2::vcall<uint32_t>(obj, 34, (void*)L.vb);
            ZCL154_SubVec(L.vb, L.vb, L.va);
            float dist;
            ZCL154_Len(&dist, L.vb);
            const float f = h2::vcall<float>(base, 96, rd<uint32_t>(node, 0));
            uint32_t fb;
            memcpy(&fb, &f, 4);
            fb &= 0x7FFFFFFFu;
            float fa;
            memcpy(&fa, &fb, 4);
            float best;
            memcpy(&best, &L.best, 4);
            if (fa < h2::g<float>(0x00648108) && dist > h2::g<float>(0x00648104) && dist < h2::g<float>(0x00648100) && dist < best) {
                result = rd<uint32_t>(node, 0);
                memcpy(&L.best, &dist, 4);
            }
        }
        node = h2::vcall<void*>(rdp(self, 0x18), 21, (void*)L.it);
    }
    return result;
}

} // namespace h2::impl
