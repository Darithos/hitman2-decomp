// ZWINDOWS vtable slot 205 -- 0x004BE240 -- clear the bits `mask` in the entries of the list embedded at this+0x98 that belong to the object `geom` (and, for keyed entries, to `key`), erasing the entries whose bits become 0.
//
//   uint32_t __thiscall ZWINDOWS_vf205(ZWINDOWS* this, uint32_t mask, uint32_t key, uint32_t geom);     // RET 0xC; EAX = 0 (see below)
//
// ref  = 0x00424310([g_pSysInterface]->0x98 /*ECX*/, geom);       // GeomPtrToRef, __thiscall, 1 stack arg (g_pSysInterface is a global POINTER, read unchecked)
// list = this + 0x98;                                              // `add esi,0x98 ; test esi,esi ; jz exit` (only taken for this == 0xFFFFFF68: EAX is then `ref`)
// it[3] (12-byte frame, the original's `sub esp,0xC`);  list.vf18(it);   list.vf21(it) -> e;     // call [vt+0x48], call [vt+0x54]; the vtable is re-read from [list] before every call
// while (e) {                                                      // `test eax,eax ; jz exit`
//     if (e->0x4 == ref && (e->0x10 == 0 || e->0xC == key)) {      // cmp [eax+4],edi ; mov cl,[eax+0x10] ; test cl,cl ; jz skip ; cmp [eax+0xC],ebx
//         e->0x8 &= ~mask;                                         // and edx,ecx ; mov [eax+8],edx   (the store is unconditional on this path)
//         if (e->0x8 == 0) list.vf17(it);                          // call [vt+0x44]
//     }
//     e = list.vf21(it);
// }
// return 0;
// EAX AT THE RET: the last vf21 result (0, tested by `test eax,eax`; zero on every normal exit), or the 0x00424310 result on the unreachable `this+0x98 == 0` path.
// Callee-EAX: the list's vf18 / vf21 / vf17 (vtable 0x0065F098: 0x005AF310, 0x005AF350, 0x005AF6D0) all write the full EAX (read from the asm); the result of vf21 is a pointer / 0 that is tested as a whole.
// The list type at this+0x98 is the 0x005AF5A0 constructor's (vtable 0x0065F098). Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZWINDOWS_vf205.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOWS_vf205(void* self, void* /*edx*/, uint32_t mask, uint32_t key, uint32_t geom) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, geom);
    const uint32_t listAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x98u;
    if (listAddr == 0u) return ref;
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(listAddr));
    uint32_t it[3] = {0u, 0u, 0u};                                   // the original's 12-byte frame, handed to the list's iterator methods
    h2::vcall<uint32_t>(list, 18, it);
    void* e = h2::vcall<void*>(list, 21, it);
    while (e != nullptr) {
        if (h2::rd<uint32_t>(e, 4) == ref && (h2::rd<uint8_t>(e, 0x10) == 0 || h2::rd<uint32_t>(e, 0xC) == key)) {
            const uint32_t v = h2::rd<uint32_t>(e, 8) & ~mask;
            h2::wr<uint32_t>(e, 8, v);
            if (v == 0u) h2::vcall<uint32_t>(list, 17, it);
        }
        e = h2::vcall<void*>(list, 21, it);
    }
    return 0u;
}

} // namespace h2::impl
