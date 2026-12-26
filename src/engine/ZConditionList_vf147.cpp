// ZConditionList vtable slot 147 -- 0x0046E7D0 -- find the "best" entry among the candidates produced by this->vf162 and return the reference of its object (see ZConditionList_vf148, its only caller).
//
//   uint32_t __thiscall ZConditionList_vf147(ZConditionList* this, uint32_t* out, uint32_t a, uint32_t b);     // RET 0xC; EAX = a GeomPtrToRef result, or 0
//
// objC = 0x00424330(sys->0x98, b);  if (!objC) return 0;                  // GeomRefToPtr, __thiscall 1 arg; EAX of the early exit = that (zero) result
// V[3] = {0,0,0};  objC.vf34(V);                                           // vtable +0x88, 1 stack arg (out vec3)
// *out = 0;  this.vf163();                                                 // +0x28C, no args, result dropped
// objB = 0x00424330(sys->0x98 (re-read), a);
// C = container (0x1C bytes, SEH-protected in the original): 0x005AE590(&C) ctor;  this.vf162(&C, b, V);          // +0x288, 3 stack args
// 0x005AE270(&C, I);                                                       // begin: fills the 12-byte iterator I (I[0] = "more" flag, tested below)
// node = 0x005AE2D0(&C, I);                                                // next: returns a record pointer (EAX); I[0] != 0 while there is one
// best = 0; esi = 0;
// while (I[0] != 0) {
//     key = rec[0]; p = rec + 4;                                           // rec = node
//     cur = 0x00424330(sys->0x98 (re-read), key);
//     if (esi == 0) { esi = cur; best = p; }
//     else if ((uint8_t)this.vf164(V, objB, esi, best, cur, p)) { esi = cur; best = p; }      // +0x290, 6 stack args, only AL is tested
//     node = 0x005AE2D0(&C, I);
// }
// if (esi == 0) { 0x005AE5C0(&C); return 0; }                              // container dtor, xor eax,eax
// this.vf165(out, b, objB, &C, V, esi, best);                              // +0x294, 7 stack args, result dropped (arguments in this order: a1 = the out pointer)
// r = 0x00424310(sys->0x98 (re-read), esi);  0x005AE5C0(&C);  return r;    // GeomPtrToRef, 1 arg; EAX = r
// Frame (sub esp,0xD0): best(E-0xDC) objB(E-0xD8) V[3](E-0xD4) cur(E-0xC8) I[3](E-0xC4) C(E-0xB8 .. E-0xC, 172 bytes): kept as ONE contiguous struct so every callee has the room the original gives it.
// NOT REPRODUCED: the SEH registration of the original (FS:[0] frame with try level -1/0 around the container's lifetime; handler 0x0062DA4B unwinds C by calling its dtor on an exception).
// Without it a C++/SEH exception thrown by a callee leaks C; no normal path differs. Unwind semantic is NOT checked by the lab.
// Callee EAX: 0x00424330 (-> 0x00428470, writes EAX on every path), 0x00424310 (-> 0x004283E0 -> 0x00428370, same), 0x005AE2D0 (returns 0 or [rec]); all write EAX fully. The vf164 result is read as AL only.
// Global read: 0x006A8C64 (pointer, 4 reads). Verified in the function lab (tests/lab/ZConditionList_vf147.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZConditionList_vf147(void* self, void* /*edx*/, uint32_t* out, uint32_t a, uint32_t b) {
    struct Frame {
        void* best;
        void* objB;
        uint32_t V[3];
        void* cur;
        uint32_t I[3];
        uint32_t C[43];
    } L;
    void* objC = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), b);
    if (!objC) return (uint32_t)(uintptr_t)objC;
    L.V[0] = 0; L.V[1] = 0; L.V[2] = 0;
    h2::vcall<uint32_t>(objC, 34, (void*)L.V);
    *out = 0;
    h2::vcall<uint32_t>(self, 163);
    L.objB = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), a);
    h2::callThis<uint32_t>(0x005AE590, (void*)L.C);
    h2::vcall<uint32_t>(self, 162, (void*)L.C, b, (void*)L.V);
    h2::callThis<uint32_t>(0x005AE270, (void*)L.C, (void*)L.I);
    void* node = h2::callThis<void*>(0x005AE2D0, (void*)L.C, (void*)L.I);
    void* esi = nullptr;
    L.best = nullptr;
    if (L.I[0] != 0) {
        do {
            const uint32_t key = rd<uint32_t>(node, 0);
            void* p = (uint8_t*)node + 4;
            void* cur = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), key);
            L.cur = cur;
            if (esi == nullptr) {
                esi = cur;
                L.best = p;
            } else {
                const uint32_t r = h2::vcall<uint32_t>(self, 164, (void*)L.V, L.objB, esi, L.best, cur, p);
                if ((r & 0xFFu) != 0) {
                    esi = L.cur;
                    L.best = p;
                }
            }
            node = h2::callThis<void*>(0x005AE2D0, (void*)L.C, (void*)L.I);
        } while (L.I[0] != 0);
    }
    if (esi == nullptr) {
        h2::callThis<uint32_t>(0x005AE5C0, (void*)L.C);
        return 0u;
    }
    h2::vcall<uint32_t>(self, 165, out, b, L.objB, (void*)L.C, (void*)L.V, esi, L.best);
    void* r = h2::callThis<void*>(0x00424310, rdp(h2::gp(0x006A8C64), 0x98), esi);
    h2::callThis<uint32_t>(0x005AE5C0, (void*)L.C);
    return (uint32_t)(uintptr_t)r;
}

} // namespace h2::impl
