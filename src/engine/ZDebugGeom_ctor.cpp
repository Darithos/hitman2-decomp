// ZDebugGeom_ctor -- 0x00439D40 -- constructor: run the base constructor (0x0043BAF0), install the vtable and create three 0x1C-byte sub-objects, each built with 0x005ADE50(0x20, n)
// (n = 7, 10, 17) and stored at this+0x1C / +0x20 / +0x24 (0 when the allocation failed).
//
//   ZDebugGeom* __thiscall ZDebugGeom_ctor(ZDebugGeom* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this
//
// callThis(0x0043BAF0, this, a1, a2, a3);                                    // base constructor (RET 12), result dead
// [0x18] = 1;  [0] = vtable 0x00640C80;
// for (n, off) in ((7, 0x1C), (10, 0x20), (17, 0x24)):
//     p = cdecl 0x004DFA10(0x1C);                                           // allocator: __cdecl, one stack argument (add esp,4)
//     this[off] = p ? callThis(0x005ADE50, p, 0x20, n) : 0;                 // __thiscall, TWO stack args (RET 8) (0x20, n); the call's RESULT is what is stored
// return this;                                                              // `mov eax,esi` after the last store: EAX = this
//
// Callee-EAX: the stored value is the result of 0x005ADE50, which starts with `mov eax,ecx` and has a single `ret 8` (EAX = this = p on every path), so a plain call is exact; the lab
// mock returns a random EAX instead, so a version that stored p rather than the call's result would differ. The allocator results are stored/used as is (0x004DFA10 writes EAX itself on
// both paths). The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZDebugGeom_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZDebugGeom_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043BAF0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x18, 1u);
    wr<uint32_t>(self, 0x00, 0x00640C80u);
    uint32_t r;
    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p != 0u) r = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x20u, 7u);
    else r = 0u;
    wr<uint32_t>(self, 0x1C, r);
    p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p != 0u) r = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x20u, 0xAu);
    else r = 0u;
    wr<uint32_t>(self, 0x20, r);
    p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p != 0u) r = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x20u, 0x11u);
    else r = 0u;
    wr<uint32_t>(self, 0x24, r);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
