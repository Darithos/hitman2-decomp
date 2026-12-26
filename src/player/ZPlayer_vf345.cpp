// ZPlayer vtable slot 345 -- 0x0045C5C0 -- sibling of ZPlayer_vf344: take hold of / let go of a (geometry) object; this+0x43C holds the reference, this+0x440 the flag word (bits 0x1800 = "busy").
//
//   uint32_t __thiscall ZPlayer_vf345(ZPlayer* this, void* obj);            // RET 4; EAX: see below
//
// flags = this->0x440;                                           // EAX for the early exit
// if ((flags & 0x1800) == 0) {
//     this->0x43C = 0;
//     if (obj == 0) return flags;                                // EAX = the flag word
//     r = this.vf313();                                          // vtable +0x4E4, no args
//     if (r != 0) return r;                                      // EAX = that result
//     f = this->0x440;  vt = this->0;                            // both re-read here (in this order); r == 0 is passed on as the 2nd argument of 0x004206E0
//     this->0x440 = f | 0x1000;
//     s = 0x004206E0([0x006A8C64]->0x98, &0x6862A0, 0, &0x686234, 0x1F9);       // __thiscall, RET 0x10
//     vt[72](this, obj, s, 9);                                   // vtable +0x120 of the SAVED vtable, 3 stack args, result unused
//     r2 = 0x00424310([0x006A8C64]->0x98, obj);  this->0x43C = r2;  return r2;
// }
// this->0x440 = flags & 0xFFFFE7FF;                               // `flags` from the first load
// o = 0x00424330([0x006A8C64]->0x98, this->0x43C);
// if (o != 0) { vt = o->0;  s = 0x004206E0([0x006A8C64]->0x98, &0x686284, 0, &0x686234, 0x202);  vt[70](o, s, 0, 0); }
// this->0x43C = 0;
// if (obj == 0) return 0;
// return this.vf345(obj);                                         // vtable +0x564 (slot 345 itself; 0x0045C5C0 only: writes the whole of EAX), 1 stack arg
// Callee-EAX: 0x00424310 / 0x00424330 / 0x004206E0 / vf313 (0x00481120) / slot 345 write all of EAX (audit: not leaky); vtable slots 70 and 72 have their results ignored (overwritten later).
// Global reads: 0x006A8C64 (pointer; once per use, twice on the second path). Verified in the function lab (tests/lab/ZPlayer_vf345.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call through a vtable pointer that was read EARLIER (EBX in the original), `self` as ECX
template <class R, class... A> R ZPlayer_vf345_callVt(uint32_t vtable, unsigned slot, const void* self, A... a) {
    void* const* vt = reinterpret_cast<void* const*>(static_cast<uintptr_t>(vtable));
    return reinterpret_cast<R(__thiscall*)(const void*, A...)>(vt[slot])(self, a...);
}
} // namespace

uint32_t __fastcall ZPlayer_vf345(void* self, void* /*edx*/, void* obj) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x440);
    if ((flags & 0x1800u) == 0u) {
        h2::wr<uint32_t>(self, 0x43C, 0u);
        if (obj == nullptr) return flags;
        const uint32_t r = h2::vcall<uint32_t>(self, 313);
        if (r != 0u) return r;
        const uint32_t f = h2::rd<uint32_t>(self, 0x440);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        h2::wr<uint32_t>(self, 0x440, f | 0x1000u);
        const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t s = h2::callThis<uint32_t>(0x004206E0, helper, h2::gaddr(0x006862A0), r, h2::gaddr(0x00686234), 0x1F9u);
        ZPlayer_vf345_callVt<uint32_t>(vt, 72, self, obj, s, 9u);
        helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r2 = h2::callThis<uint32_t>(0x00424310, helper, obj);
        h2::wr<uint32_t>(self, 0x43C, r2);
        return r2;
    }
    h2::wr<uint32_t>(self, 0x440, flags & 0xFFFFE7FFu);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x43C);
    const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, helper, ref);
    if (o != nullptr) {
        helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t vt = h2::rd<uint32_t>(o, 0);
        const uint32_t s = h2::callThis<uint32_t>(0x004206E0, helper, h2::gaddr(0x00686284), 0u, h2::gaddr(0x00686234), 0x202u);
        ZPlayer_vf345_callVt<uint32_t>(vt, 70, o, s, 0u, 0u);
    }
    h2::wr<uint32_t>(self, 0x43C, 0u);
    if (obj == nullptr) return 0u;
    return h2::vcall<uint32_t>(self, 345, obj);
}

} // namespace h2::impl
