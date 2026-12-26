// FUN_00504e50 -- 0x00504E50 -- method of hm2weapons.cpp (thiscall, ONE stack argument `target`, RET 4): when target != 0, ask the object for its owner through virtual slot 9 (+0x24, no argument),
// take that object's field +8 and resolve it with 0x005BF190 (a lookup returning an object `e`), let `this` fill two 3-float style out-buffers with slot 33 (+0x84) and `e` transform them with slot 38
// (+0x98), then call 0x00441320(e, A, B, target, 0, 0, 0) and return its EAX; target == 0 returns 0 and calls nothing.
//
//   uint32_t __thiscall FUN_00504e50(void* this, uint32_t target);    // RET 4
//
//   if (target == 0) return 0;                              // `xor eax,eax` before the test
//   o = this->vf9();                                        // `call [eax+0x24]`, no pushes
//   e = 0x005BF190([o+8]);                                  // __thiscall, plain RET, writes EAX on every path (read from its asm)
//   this->vf33(&A, &B);                                     // `call [edx+0x84]`, two stack arguments (pushed: &B then &A), A = frame+0x0C, B = frame+0x00
//   e->vf38(&A, &B);                                        // `call [edx+0x98]`, two stack arguments (same order)
//   return 0x00441320(e, &A, &B, target, 0, 0, 0);          // __thiscall, SIX stack arguments (RET 24); its EAX is written on its paths (0 / EBP / a call result), returned as is
//
// LOCAL FRAME (R2): the original reserves `sub esp,0x30`: the two out-buffers live in it (B = frame+0x00 .. 0x0B, A = frame+0x0C .. 0x2F); the C++ keeps a 0x30-byte frame with the same layout so a
// callee writing the whole region stays inside it. Every push before a call is popped by that call (the stack arithmetic after each call, `lea ...,[esp+..]`, assumes it): no leftover push, so the
// slots are written normally; RECEIVER CLASSES ARE UNKNOWN here (this = a hm2weapons class, no stored vtable seen; the vtable pop sets of slots 9/33/38 in the wide list are [0,1,2,3,5,7] /
// [0,1,2,3] / [0,1,2,4]). No direct caller known to the prep. Size 106. Verified in tests/lab/FUN_00504e50.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00504e50(void* self, void* /*edx*/, uint32_t target) {
    if (target == 0u) return 0u;
    alignas(16) uint8_t frame[0x30];
    void* const A = frame + 0x0C;
    void* const B = frame;
    void* const o = h2::vcall<void*>(self, 9);
    void* const e = h2::callThis<void*>(0x005BF190, h2::rdp(o, 8));
    h2::vcall<uint32_t>(self, 33, reinterpret_cast<uint32_t>(A), reinterpret_cast<uint32_t>(B));
    h2::vcall<uint32_t>(e, 38, reinterpret_cast<uint32_t>(A), reinterpret_cast<uint32_t>(B));
    return h2::callThis<uint32_t>(0x00441320, e, reinterpret_cast<uint32_t>(A), reinterpret_cast<uint32_t>(B), target, 0u, 0u, 0u);
}

} // namespace h2::impl
