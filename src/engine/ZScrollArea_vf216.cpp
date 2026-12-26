// ZScrollArea vtable slot 216 -- 0x004C2310 -- replace the scrollbar object at +0xA4: unregister the old one from its window, store the new one, register it.
//
//   uint32_t __thiscall ZScrollArea_vf216(ZScrollArea* this, ZControl* newObj);            // RET 4; EAX = the result of this.vf211() (the last call before the RET)
//
// if (this->0xA4 != 0) {                                    // `mov eax,[esi+0xa4] ; test eax,eax ; jz`
//     x = this.vf170();                                     // slot 0x2A8/4 (no args), the window/parent object
//     vt = x->vtable;                                       // `mov ebx,[edi]`, read BEFORE the ToRef call
//     ref = 0x00424310(sys->0x98, this->0xA4);              // GeomPtrToRef (__thiscall, 1 arg, RET 4); sys = [0x006A8C64], pointer read UNCHECKED
//     slot = ref via 0x004BE970(&slot, ref)                 // __thiscall, RET 4: `*ecx = arg` on a 4-byte stack slot (the original pushes ECX as the slot)
//     vt[0x334/4 = 205](x, 0x80000, slot, this);            // 3 stack args pushed as: this, slot, 0x80000
// }
// this->0xA4 = newObj;
// if (newObj != 0) {
//     vt = newObj->vtable;                                  // read before the ToRef call
//     ref = 0x00424310([0x006A8C64]->0x98, this);           // the global is re-read
//     vt[0x2CC/4 = 179](newObj, ref);                       // 1 stack arg
//     y = this.vf170();
//     helper = [0x006A8C64]->0x98;                          // re-read of the global, BEFORE this->0xA4 is re-read
//     vt = y->vtable;
//     ref = 0x00424310(helper, this->0xA4);   slot = ref via 0x004BE970(&slot, ref)
//     vt[0x330/4 = 204](y, 0x80000, slot, this, 0x41200000 /*10.0f*/, 1);   // 5 stack args
// }
// return this.vf211();                                      // slot 0x34C/4 = 211, no args
//
// Global read: 0x006A8C64 (g_pSysInterface, pointer, three reads, one before each use). EAX AT THE RET: the result of slot 211 of THIS. In the ZScrollArea class that is 0x004C23E0
// (ZScrollArea_vf211), which writes ALL of EAX on every path before it returns (`mov eax,[esi+0xa4]` first; the vf48 calls it ends in get EAX preloaded by their own thunks), so the entry EAX
// of the call does not matter and a plain vcall returns it. The results of the other calls are never returned. The 4BE970 stack slot is 4 bytes (all the callee writes).
// Verified in the function lab (tests/lab/ZScrollArea_vf216.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
typedef uint32_t(__thiscall* Thunk3)(void*, uint32_t, uint32_t, void*);
typedef uint32_t(__thiscall* Thunk5)(void*, uint32_t, uint32_t, void*, uint32_t, uint32_t);
typedef uint32_t(__thiscall* Thunk1)(void*, uint32_t);
inline void** vtOf(void* obj) { return reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0))); }
} // namespace

uint32_t __fastcall ZScrollArea_vf216(void* self, void* /*edx*/, void* newObj) {
    if (rd<uint32_t>(self, 0xA4) != 0u) {
        void* const x = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 170)));
        const uint32_t cur = rd<uint32_t>(self, 0xA4);
        void* const sys = h2::gp(0x006A8C64);
        void** const vt = vtOf(x);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys, 0x98), cur);
        uint32_t slot = 0;
        h2::callThis<uint32_t>(0x004BE970, &slot, ref);
        reinterpret_cast<Thunk3>(vt[205])(x, 0x80000u, slot, self);
    }
    wr<uint32_t>(self, 0xA4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(newObj)));
    if (newObj != nullptr) {
        void* const sys = h2::gp(0x006A8C64);
        void** const vt = vtOf(newObj);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys, 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
        reinterpret_cast<Thunk1>(vt[179])(newObj, ref);
        void* const y = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 170)));
        void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t cur = rd<uint32_t>(self, 0xA4);
        void** const vt2 = vtOf(y);
        const uint32_t ref2 = h2::callThis<uint32_t>(0x00424310, helper, cur);
        uint32_t slot = 0;
        h2::callThis<uint32_t>(0x004BE970, &slot, ref2);
        reinterpret_cast<Thunk5>(vt2[204])(y, 0x80000u, slot, self, 0x41200000u, 1u);
    }
    return h2::vcall<uint32_t>(self, 211);
}

} // namespace h2::impl
