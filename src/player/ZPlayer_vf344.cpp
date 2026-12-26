// ZPlayer vtable slot 344 -- 0x0045C4A0 -- take hold of / let go of a (geometry) object: this+0x43C holds the reference, this+0x440 the flag word (bits 0x1800 = "busy").
//
//   uint32_t __thiscall ZPlayer_vf344(ZPlayer* this, void* obj);            // RET 4; EAX: see below
//
// flags = this->0x440;                                           // EAX for the early exit
// if ((flags & 0x1800) == 0) {
//     this->0x43C = 0;
//     if (obj == 0) return flags;                                // EAX = the flag word
//     this.vf313();                                              // vtable +0x4E4, no args, result unused
//     this->0x440 |= 0x800;                                      // read-modify-write of the current value (not of `flags`)
//     vt = obj->0;                                               // the vtable pointer is read NOW (before the two calls below), EBX
//     ref = 0x00424310([0x006A8C64]->0x98, this);                // GeomPtrToRef, __thiscall, 1 stack arg
//     s = 0x004206E0([0x006A8C64]->0x98, &0x686290, 0, &0x686234, 0x1E0);        // __thiscall, RET 0x10: (0x686290, 0, 0x686234, 0x1E0)
//     vt[70](obj, s, ref, 0);                                    // vtable +0x118 of the SAVED vtable, 3 stack args, result unused
//     r = 0x00424310([0x006A8C64]->0x98, obj);  this->0x43C = r;  return r;
// }
// this->0x440 = flags & 0xFFFFE7FF;                               // `flags` from the first load
// o = 0x00424330([0x006A8C64]->0x98, this->0x43C);                // GeomRefToPtr
// if (o != 0) { vt = o->0;  s = 0x004206E0([0x006A8C64]->0x98, &0x686284, 0, &0x686234, 0x1E9);  vt[70](o, s, 0, 0); }
// this->0x43C = 0;
// if (obj == 0) return 0;                                         // EAX = obj = 0
// return this.vf344(obj);                                         // vtable +0x560 (slot 344 itself, 0x0045C4A0 / 0x0051A3A0: both write the whole of EAX), 1 stack arg
// (The 0x686234 / 0x686284 / 0x686290 operands are addresses of .data strings: h2::gaddr.)
// Callee-EAX: 0x00424310 / 0x00424330 / 0x004206E0 / slot 344 write all of EAX (audit: not leaky); vf313 and vtable slot 70 (0x005AE010 can leave EAX untouched) have their results ignored (overwritten
// by the next `mov eax,[0x6A8C64]` / `mov eax,[esp+..]`), so a plain call is exact.
// Global reads: 0x006A8C64 (pointer; read afresh before each use: three times on the first path, twice on the second). Verified in the function lab (tests/lab/ZPlayer_vf344.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call through a vtable pointer that was read EARLIER (EBX in the original), `self` as ECX
template <class R, class... A> R ZPlayer_vf344_callVt(uint32_t vtable, unsigned slot, const void* self, A... a) {
    void* const* vt = reinterpret_cast<void* const*>(static_cast<uintptr_t>(vtable));
    return reinterpret_cast<R(__thiscall*)(const void*, A...)>(vt[slot])(self, a...);
}
} // namespace

uint32_t __fastcall ZPlayer_vf344(void* self, void* /*edx*/, void* obj) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x440);
    if ((flags & 0x1800u) == 0u) {
        h2::wr<uint32_t>(self, 0x43C, 0u);
        if (obj == nullptr) return flags;
        h2::vcall<uint32_t>(self, 313);
        h2::wr<uint32_t>(self, 0x440, h2::rd<uint32_t>(self, 0x440) | 0x800u);
        const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, self);
        helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t s = h2::callThis<uint32_t>(0x004206E0, helper, h2::gaddr(0x00686290), 0u, h2::gaddr(0x00686234), 0x1E0u);
        ZPlayer_vf344_callVt<uint32_t>(vt, 70, obj, s, ref, 0u);
        helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424310, helper, obj);
        h2::wr<uint32_t>(self, 0x43C, r);
        return r;
    }
    h2::wr<uint32_t>(self, 0x440, flags & 0xFFFFE7FFu);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x43C);
    const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, helper, ref);
    if (o != nullptr) {
        helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t vt = h2::rd<uint32_t>(o, 0);
        const uint32_t s = h2::callThis<uint32_t>(0x004206E0, helper, h2::gaddr(0x00686284), 0u, h2::gaddr(0x00686234), 0x1E9u);
        ZPlayer_vf344_callVt<uint32_t>(vt, 70, o, s, 0u, 0u);
    }
    h2::wr<uint32_t>(self, 0x43C, 0u);
    if (obj == nullptr) return 0u;
    return h2::vcall<uint32_t>(self, 344, obj);
}

} // namespace h2::impl
