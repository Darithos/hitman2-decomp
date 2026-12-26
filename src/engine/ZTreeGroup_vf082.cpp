// ZTreeGroup vtable slot 82 -- 0x00455700 -- walk the group's geometry list and refresh every geometry node it yields.
//
//   uint32_t __thiscall ZTreeGroup_vf082(ZTreeGroup* this);          // plain RET; EAX = see below
//
// thiscall 0x00425D50(this)                                          (stub: jmp 0x00404C80 = CheckAndMakeStaticContainer, a bare `ret`; result ignored)
// list = this.vf190()  (vtable +0x2F8: ZTreeGroup_vf190 returns [this+0x71]);   if (list == 0) return 0;      <- EAX = list = 0
// frame (the original's `sub esp,0x100`, locals at S+4 .. S+0x104; S = esp after the pushes):
//   iterator  3 dwords at S+0x04   (written by 0x005AE270, advanced by 0x005AE2D0)
//   callback  object   at S+0x10   ([+0x00] = 1.0f by 0x005C83A0, [+0x04] = 0x005C8340 (a callback address), [+0x44] = &holder)
//   holder             at S+0x58   (0xAC bytes; a ZWINOBJSPRITEHOLDER-like list, ctor 0x005AE590, dtor 0x005AE5C0)
// thiscall 0x005AE590(holder);  thiscall 0x005C83A0(callback);  [callback+0x44] = holder;  [callback+0x04] = 0x005C8340;
// thiscall 0x005C82E0(list, callback)  (RET 4);   thiscall 0x005AE270(holder, iter) (RET 4);   r = thiscall 0x005AE2D0(holder, iter) (RET 4; EAX = 0 or [x]: the whole EAX is written)
// while (iter[0] != 0) {                                             (iter[0] is re-read from memory: the mocks / the real callee change it)
//     g = thiscall 0x00424320(*(g_pSysInterface + 0x98), r)           (re-reads the global every pass; RET 4; = ZEngineDataBase::GeomRefToBasePtr, tail-jumps to 0x00428400 which writes all of EAX)
//     if (g) { thiscall 0x005BE0B0(g, 0) (RET 4);  thiscall 0x005BE010(g) (RET 0); }
//     r = thiscall 0x005AE2D0(holder, iter);
// }
// return thiscall 0x005AE5C0(holder)                                 (the holder destructor, RET 0)
//
// EAX AT THE RET: the result of 0x005AE5C0 (nothing is written after it). That callee never writes EAX at its end (its last instructions are pops / `mov fs:[0],ecx` / `ret`), so
// the value is the EAX it had when it was CALLED: the result r of the last 0x005AE2D0 call (nothing touches EAX between that call and the destructor call), unless its loop
// runs the virtual [vtable+0x64] (then that callee's result). So the destructor is called through a naked thunk that preloads EAX = r (callee-EAX rule, see
// src/engine/ZLNKOBJ_vf110.cpp); the early exit returns 0 (EAX = ESI = list = 0).
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0], try level stores) is not reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZTreeGroup_vf082.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZTreeGroup_vf082(void* self, void* /*edx*/) {
    uint32_t frame[0x40];                                   // the original's 0x100 bytes of locals (S+4 .. S+0x104)
    uint8_t* const f = reinterpret_cast<uint8_t*>(frame);
    void* const iter = f + 0x00;                            // S+0x04
    void* const cb = f + 0x0C;                              // S+0x10
    void* const holder = f + 0x54;                          // S+0x58
    h2::callThis<uint32_t>(0x00425D50, self);
    const uint32_t list = h2::vcall<uint32_t>(self, 190);
    if (list == 0u) return 0u;
    h2::callThis<uint32_t>(0x005AE590, holder);
    h2::callThis<uint32_t>(0x005C83A0, cb);
    wr<uint32_t>(cb, 0x44, U(holder));
    wr<uint32_t>(cb, 0x04, 0x005C8340u);
    h2::callThis<uint32_t>(0x005C82E0, reinterpret_cast<const void*>(static_cast<uintptr_t>(list)), cb);
    h2::callThis<uint32_t>(0x005AE270, holder, iter);
    uint32_t r = h2::callThis<uint32_t>(0x005AE2D0, holder, iter);
    while (rd<uint32_t>(iter, 0) != 0u) {
        const void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t g = h2::callThis<uint32_t>(0x00424320, engine, r);
        if (g != 0u) {
            h2::callThis<uint32_t>(0x005BE0B0, reinterpret_cast<const void*>(static_cast<uintptr_t>(g)), 0u);
            h2::callThis<uint32_t>(0x005BE010, reinterpret_cast<const void*>(static_cast<uintptr_t>(g)));
        }
        r = h2::callThis<uint32_t>(0x005AE2D0, holder, iter);
    }
    return CallThisEax0(h2::resolveCall(0x005AE5C0), U(holder), r);
}

} // namespace h2::impl
