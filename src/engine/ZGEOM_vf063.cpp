// ZGEOM vtable slot 63 -- 0x0043D830 -- for every entry of this object's child list: if the entry resolves to a live descriptor whose +0x28 is set and whose flag word (+0x20) shares bits with
// (mask & 0x58), tell the descriptor (vtable slot 23 / 16), clearing those bits. The list is first copied into a local ZWINOBJSPRITEHOLDER (0xAC bytes) and then walked through it.
//
//   uint32_t __thiscall ZGEOM_vf063(ZGEOM* this, uint32_t mask);        // RET 4; EAX = see below
//
//   o = [this+0x10];   if (!o) return o (= 0);                           // EAX = [this+0x10]
//   m = mask & 0x58;   if (![o+8]) return o;                             // EAX = the owner pointer
//   H B;  0x005AE590(B);                                                  // ctor, __thiscall, no args (EAX = this; result ignored); B = 0xAC bytes, A (iterator) = 12 bytes
//   if (L = [[this+0x10]+8]) {                                            // [this+0x10] and [+8] re-read after the ctor
//       L.vf18(&A);  it = [[this+0x10]+8].vf20(&A);                       // list slots 18 / 20 (vtable +0x48 / +0x50), __thiscall, 1 stack arg (RET 4)
//       while (A[0] != 0) { 0x005ADEC0(B, it);  it = [[this+0x10]+8].vf20(&A); }    // B.add(it)
//   }
//   0x005AE270(B, &A);  last = 0x005AE2D0(B, &A);                         // begin / next (RET 4), `next` returns the entry's handle or 0
//   while (A[0] != 0) {
//       d = thiscall 0x0040D7D0(ecx = last);                              // handle -> descriptor
//       if (d && [d+0x28] && ([d+0x20] & m)) { d.vf23(m, 0); [d+0x20] &= ~m; d.vf16(this); }      // vtable +0x5C (2 args, RET 8) and +0x40 (1 arg, RET 4)
//       last = 0x005AE2D0(B, &A);
//   }
//   return 0x005AE5C0(B)                                                 // B's destructor (RET 0); its result is returned
//
// EAX AT THE RET: normal path: the result of the destructor 0x005AE5C0. It writes EAX on every path: when B's node list is empty ([B+4] == 0) EAX is the `mov eax,fs:[0]` of its own SEH prologue (= the
// caller's SEH frame address: STACK JUNK in the original, the address of ITS exception registration; ours is a different value in the game, so that case cannot be bit-identical and no caller can
// use it; the call is reproduced and its result returned), otherwise the result of its last slot-25 node-free call (0x005AE630, writes all of EAX). So no entry-EAX preload is needed.
// Early exits: EAX = [this+0x10] (0 or the owner pointer). Other callee results: slot 20 result (pushed to 0x005ADEC0): every class' slot-20 target writes all of EAX (statically checked,
// tools/audit_callee_eax.py `leaky`); 0x005AE2D0 ends in `mov eax,[eax]`/xor.
// R2: B is 0xAC bytes and A is 12 bytes (the original's `sub esp,0xB8` = 12 + 0xAC); the callees write the whole objects. The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced.
// Verified in the function lab (tests/lab/ZGEOM_vf063.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline void* PW(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline const void* list(const void* self) { return h2::rdp(h2::rdp(self, 0x10), 0x08); }      // [[this+0x10]+8]
}

uint32_t __fastcall ZGEOM_vf063(void* self, void* /*edx*/, uint32_t mask) {
    const uint32_t me = A(self);
    const uint32_t owner = h2::rd<uint32_t>(self, 0x10);
    if (owner == 0u) return 0u;
    const uint32_t m = mask & 0x58u;
    if (h2::rd<uint32_t>(P(owner), 0x08) == 0u) return owner;

    uint8_t B[0xAC];                                        // the local ZWINOBJSPRITEHOLDER
    uint32_t it_[3];                                        // the iterator (12 bytes)
    h2::callThis<uint32_t>(0x005AE590, B);
    const void* l = list(self);
    if (l != nullptr) {
        h2::vcall<uint32_t>(l, 18, A(it_));
        uint32_t it = h2::vcall<uint32_t>(list(self), 20, A(it_));
        while (it_[0] != 0u) {
            h2::callThis<uint32_t>(0x005ADEC0, B, it);
            it = h2::vcall<uint32_t>(list(self), 20, A(it_));
        }
    }
    h2::callThis<uint32_t>(0x005AE270, B, A(it_));
    uint32_t last = h2::callThis<uint32_t>(0x005AE2D0, B, A(it_));
    while (it_[0] != 0u) {
        const uint32_t d = h2::callThis<uint32_t>(0x0040D7D0, P(last));
        if (d != 0u && h2::rd<uint32_t>(P(d), 0x28) != 0u && (h2::rd<uint32_t>(P(d), 0x20) & m) != 0u) {
            h2::vcall<uint32_t>(P(d), 23, m, 0u);
            h2::wr<uint32_t>(PW(d), 0x20, h2::rd<uint32_t>(P(d), 0x20) & ~m);
            h2::vcall<uint32_t>(P(d), 16, me);
        }
        last = h2::callThis<uint32_t>(0x005AE2D0, B, A(it_));
    }
    return h2::callThis<uint32_t>(0x005AE5C0, B);
}

} // namespace h2::impl
