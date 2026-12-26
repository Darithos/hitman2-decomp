// ZItem vtable slot 190 -- 0x00473B40 -- walk the entries of the list object at this+0x74; resolve each one's geometry and, if it is old enough, move the entry over to the other lists.
//
//   uint32_t __thiscall ZItem_vf190(ZItem* this);            // plain RET; EAX: see below (callers may read it)
//
// frame: a 12-byte iterator `it` (the original's [S0-0xC, S0), handed to the list as &it)
// sys = [g_pSysInterface];  t = sys->0x38;                                               (ONE read of the global here; t is kept in EBP, not re-read)
// l = this->0x74;  if (l == 0) return sys;                                               (EAX = the pointer read from the global, still in EAX from the first instruction)
// l->vf18(&it);  e = this->0x74->vf21(&it);  if (e == 0) return 0;                       (slot 0x48 / 0x54, one argument; EAX = e = 0)
// loop {
//     g = 0x00424330([g_pSysInterface]->0x98, *(uint32_t*)e);                            (the global is RE-READ every turn; GeomRefToPtr, __thiscall, RET 4)
//     if (g == 0) {
//         this->0x74->vf17(&it);                                                         (slot 0x44)
//     } else {
//         f = __ftol( this->0x74->vf33(e) * [0x0063BC20] );                               (slot 0x84 returns a float in ST0; x87 FMUL + 0x005A145C in a naked thunk)
//         if ((int)t < (int)f) return f;                                                  (`cmp ebp,eax ; jl exit`: signed; EAX = the __ftol result)
//         this->0x70->vf16(*(uint32_t*)e);  this->0x6C->vf16(*(uint32_t*)e);              (slot 0x40, one argument; objects of any class)
//         this->0x74->vf17(&it);
//         g->vf127(1);                                                                    (slot 0x1FC)
//     }
//     e = this->0x74->vf21(&it);  if (e == 0) return 0;
// }
// EAX AT THE RET: the global pointer (no list), 0 (list exhausted), the __ftol result (stop). Callee-EAX: 0x00424330 writes the full EAX on every path (the result is tested and used as a pointer),
//   slot 21 (all 3 targets) is not leaky (its result is tested / used as a pointer), 0x005A145C writes EAX; the results of slots 18 / 17 / 16 / 127 / 33 are not returned.
// R2: only `&it` is handed to the game, a 12-byte local like the original's iterator room.
// Global reads: 0x006A8C64 (g_pSysInterface, pointer): once at the entry (+0x38, and the value itself is the EAX of the empty-list exit), then once per list entry (+0x98). 0x0063BC20 is a .rdata float.
// Verified in the function lab (tests/lab/ZItem_vf190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// push arg ; mov ecx,obj ; call fn (vf33: __thiscall, one argument, RET 4, float in ST0) ; fmul dword [0x63BC20] ; call ftol (0x005A145C: ST0 -> EAX)
__declspec(naked) uint32_t __stdcall ZItem_vf190_Vf33Ftol(uintptr_t fn, uintptr_t ftol, const void* obj, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]       // arg
        mov  ecx, [esp + 16]            // obj (one push later)
        call dword ptr [esp + 8]        // fn
        fmul dword ptr ds:[0x0063BC20]
        call dword ptr [esp + 8]        // ftol (the callee popped its argument: the 4 argument slots are back where they were)
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZItem_vf190(void* self, void* /*edx*/) {
    uint8_t it[12];
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t t = rd<uint32_t>(sys, 0x38);
    if (rdp(self, 0x74) == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys));
    h2::vcall<uint32_t>(rdp(self, 0x74), 18, static_cast<void*>(it));
    uint32_t e = h2::vcall<uint32_t>(rdp(self, 0x74), 21, static_cast<void*>(it));
    if (e == 0u) return 0u;
    for (;;) {
        const void* const ep = reinterpret_cast<const void*>(static_cast<uintptr_t>(e));
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), rd<uint32_t>(ep, 0));
        const void* const o74 = rdp(self, 0x74);
        if (g == 0u) {
            h2::vcall<uint32_t>(o74, 17, static_cast<void*>(it));
        } else {
            void** const vt74 = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(o74, 0)));
            const uint32_t f = ZItem_vf190_Vf33Ftol(reinterpret_cast<uintptr_t>(vt74[33]), h2::resolveCall(0x005A145C), o74, e);
            if (static_cast<int32_t>(t) < static_cast<int32_t>(f)) return f;
            h2::vcall<uint32_t>(rdp(self, 0x70), 16, rd<uint32_t>(ep, 0));
            h2::vcall<uint32_t>(rdp(self, 0x6C), 16, rd<uint32_t>(ep, 0));
            h2::vcall<uint32_t>(rdp(self, 0x74), 17, static_cast<void*>(it));
            h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(g)), 127, 1u);
        }
        e = h2::vcall<uint32_t>(rdp(self, 0x74), 21, static_cast<void*>(it));
        if (e == 0u) return 0u;
    }
}

} // namespace h2::impl
