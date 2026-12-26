// ZTRACKLNKHM2 vtable slot 411 -- 0x0050AB00 -- make sure the "Inventory" child exists (create + flag it), then link the window object returned by vf410(arg) to this.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf411(ZTRACKLNKHM2* this, uint32_t arg);            // RET 4; EAX = 0, or the object Y returned by W.vf170 (full pointer)
//
// if (this.vf58(&"Inventory" /*0x00687960, address of a global string*/) == 0) {          // slot 0xE8/4, 1 arg; the WHOLE EAX is tested
//     O = this.vf61(&"ZGEOM_Inventory" /*0x00689374*/, -1);                               // slot 0xF4/4, args pushed as (-1, 0x689374)
//     O.vf20(1, 0, 0);                                                                    // slot 0x50/4, THREE stack args pushed as 0, 0, 1 (EAX = O's vtable pointer at the call; the result is ignored)
//     O->8 |= 4;                                                                          // read [O+8] and O's vtable AFTER the first call, store before the second
//     O.vf20(2, 0, 0);
// }
// W = this.vf410(arg);                                                                    // slot 0x668/4, 1 arg (the stack argument is read here, after the code above)
// if (W == 0) return 0;                                                                   // EAX = W = 0
// X = [[0x006A8C64]->0x98 + 0xAD8];                                                       // two dependent loads, g_pSysInterface (pointer, UNCHECKED) read #1
// Y = W.vf170(X);                                                                         // slot 0x2A8/4, 1 arg, ECX = W
// vtY = Y->vtable;                                                                        // `mov ebx,[edi]`, read BEFORE the next call
// Z = this.vf9();                                                                         // slot 0x24/4, NO args (0x0043EDE0 is RET 0). The `push 1` before it is the LAST argument of vf179
// ref = 0x00424310([0x006A8C64]->0x98, this);                                             // GeomPtrToRef (__thiscall, 1 arg, RET 4); global read #2
// vtY[0x2CC/4 = 179](Y, ref, Z, 1);                                                       // 3 stack args pushed as (1, Z, ref): Y is a ZItem (made by ZItemTemplate vf170 0x00472CF0),
//                                                                                         //   whose slot 179 is 0x00473D00 (ZItemContainer: 0x00479050), both RET 0xC
// return Y;                                                                               // `mov eax,edi`
// 2026-11-18: read before as this.vf9(1) + vtY[179](Y, ref, Z). Plain C++ calls whose pops cancel (EBP frame), so the arguments vf179 saw were the same by accident; fixed anyway.
//
// EAX AT THE RET: 0 (early) or Y. Y is dereferenced right after the call, so W.vf170 writes the whole EAX; slot 9 of the ZTRACKLNKHM2 family is ZGEOM_vf009 (0x0043EDE0, writes EAX on both
// paths), whose result goes whole into the next call; slot 58 (0x0043DB70) and slot 61 (0x0043DA30) write the whole EAX. Global reads: 0x006A8C64 (pointer, 2 reads); 0x00687960 / 0x00689374
// are passed by ADDRESS only (h2::gaddr).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf411.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
typedef uint32_t(__thiscall* VF3)(void*, uint32_t, uint32_t, uint32_t);
}

uint32_t __fastcall ZTRACKLNKHM2_vf411(void* self, void* /*edx*/, uint32_t arg) {
    if (h2::vcall<uint32_t>(self, 58, h2::gaddr(0x00687960)) == 0u) {
        void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 61, h2::gaddr(0x00689374), 0xFFFFFFFFu)));
        h2::vcall<uint32_t>(o, 20, 1u, 0u, 0u);
        const uint32_t flags = rd<uint32_t>(o, 8);
        void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(o, 0)));
        wr<uint32_t>(o, 8, flags | 4u);
        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(vt[20])(o, 2u, 0u, 0u);
    }
    void* const w = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 410, arg)));
    if (w == nullptr) return 0u;
    const uint32_t x = rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    void* const y = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(w, 170, x)));
    void** const vty = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(y, 0)));
    const uint32_t z = h2::vcall<uint32_t>(self, 9);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    reinterpret_cast<VF3>(vty[179])(y, ref, z, 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(y));
}

} // namespace h2::impl
