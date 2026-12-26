// ZWINOBJSPRITEHOLDER vtable slot 38 -- 0x005AF3B0 -- unlink the node at (a1 + this->0x18 * 4 - 8) from this holder's doubly linked list, after handing it to the lazily created pool object this->0x24.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf038(ZWINOBJSPRITEHOLDER* this, uint32_t a1);    // RET 4; EAX = the node's `next` field as read at the end (0 or the next node)
//
//   node = a1 + this->0x18 * 4 - 8;                          // lea esi,[ecx+eax*4-8]  (32-bit wrap-around; the node lives inside a1's array)
//   if (this->0x24 == 0) {                                   // lazily create the pool object (0x1C bytes) with the engine allocator or, without one, the CRT malloc
//       cell = [0x006643CC]; alloc = [cell];                 // .rdata constant 0x006A8C58 -> the allocator-pointer global
//       p = alloc ? alloc->slot1(0x1C) : 0x005A0D7B(0x1C);   // `mov eax,[ecx]; call [eax+4]`  /  cdecl malloc, `add esp,4`
//       if (p) { [p]=0x0063B530 (vtable); [p+0x10]=8; [p+0x14]=0; [p+0x18]=1; [p+0xC]=8; [p+4]=0; [p+8]=0; }   // in this order
//       this->0x24 = p;                                      // `xor eax,eax` when the allocation failed: p = 0 is stored
//   }
//   this->0x24->slot1(node);                                 // `mov ecx,[edi+0x24]; mov edx,[ecx]; push esi; call [edx+4]`: this->0x24 and its vtable RE-READ (a failed allocation
//                                                            //  stores 0 and the original then dereferences null: it crashes, and so does this version)
//   prev = [node];                                           // everything below is read AFTER the call: the callee may have changed the node
//   if (prev) [prev+4] = [node+4]; else this->0x1C = [node+4];           // `mov ecx,[esi+4]; mov [eax+4],ecx` / `mov edx,[esi+4]; mov [edi+0x1C],edx`
//   next = [node+4];                                         // `mov eax,[esi+4]` RE-READ after the store above (the store may have hit node+4)
//   if (next) [next] = [node]; else this->0x20 = [node];                 // `mov ecx,[esi]; mov [eax],ecx` / `mov edx,[esi]; mov [edi+0x20],edx`
//   [node+4] = 0; [node] = 0;                                // in this order, both paths
//   return next;                                             // EAX = `next` on both paths (0 on the else path)
//
// EAX AT THE RET: the value last loaded into EAX is `next` ([node+4] read at 0x005AF42F), never a callee's result: the slot-1 call's EAX is overwritten by `mov eax,[esi]` right after it.
// Callee-EAX is irrelevant for the allocator results too (a result is tested and used as a pointer; neither 0x0041B630 nor 0x005A0D7B is leaky: tools/audit_callee_eax.py).
// ARITY: slot 1 of the pool object's vtable 0x0063B530 is 0x005ADEC0 (RET 4); of the generic ZObject vtables 0x0043C1A0 (RET 4); the allocator's slot 1 0x0041B630 (RET 4).
// Globals: 0x006643CC is .rdata (constant, read with g<>); the allocator global 0x006A8C58 is reached THROUGH it (the lab test declares it as a pointer fixture).
// NOT DRIVEN BY THE LAB (original only, a vectored handler lets the original continue): the failed-allocation path, where `this->0x24 = 0` and the call dereferences null: the original
// crashes there on page 0, this version performs the same `[0]` read. UNCHECKED BY THE LAB: the real allocator / pool object code (mocked) and node memory outside the test arena.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf038.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf038(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x18);
    const uint32_t node = a1 + cnt * 4u - 8u;
    if (h2::rd<uint32_t>(self, 0x24) == 0u) {
        const void* const alloc = h2::rdp(PP(h2::g<uint32_t>(0x006643CC)), 0);
        uint32_t p;
        if (alloc != nullptr) {
            p = h2::vcall<uint32_t>(alloc, 1, 0x1Cu);
        } else {
            p = h2::callCdecl<uint32_t>(0x005A0D7B, 0x1Cu);
        }
        if (p != 0u) {
            void* const o = PP(p);
            h2::wr<uint32_t>(o, 0x00, 0x0063B530u);
            h2::wr<uint32_t>(o, 0x10, 8u);
            h2::wr<uint32_t>(o, 0x14, 0u);
            h2::wr<uint32_t>(o, 0x18, 1u);
            h2::wr<uint32_t>(o, 0x0C, 8u);
            h2::wr<uint32_t>(o, 0x04, 0u);
            h2::wr<uint32_t>(o, 0x08, 0u);
        }
        h2::wr<uint32_t>(self, 0x24, p);
    }
    h2::vcall<uint32_t>(h2::rdp(self, 0x24), 1, node);
    void* const n = PP(node);
    const uint32_t prev = h2::rd<uint32_t>(n, 0);
    if (prev != 0u) {
        const uint32_t nx = h2::rd<uint32_t>(n, 4);
        h2::wr<uint32_t>(PP(prev), 4, nx);
    } else {
        const uint32_t nx = h2::rd<uint32_t>(n, 4);
        h2::wr<uint32_t>(self, 0x1C, nx);
    }
    const uint32_t next = h2::rd<uint32_t>(n, 4);
    if (next != 0u) {
        const uint32_t pv = h2::rd<uint32_t>(n, 0);
        h2::wr<uint32_t>(PP(next), 0, pv);
        h2::wr<uint32_t>(n, 4, 0u);
        h2::wr<uint32_t>(n, 0, 0u);
    } else {
        const uint32_t pv = h2::rd<uint32_t>(n, 0);
        h2::wr<uint32_t>(self, 0x20, pv);
        h2::wr<uint32_t>(n, 4, 0u);
        h2::wr<uint32_t>(n, 0, 0u);
    }
    return next;
}

} // namespace h2::impl
