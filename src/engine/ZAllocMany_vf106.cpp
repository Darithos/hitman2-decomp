// ZAllocMany vtable slot 106 -- 0x00460460 -- like vf105 but with the element handed over to `parent` BEFORE it is initialised, and with two extra arguments forwarded to elem.vf30.
//
//   uint32_t __thiscall ZAllocMany_vf106(ZAllocMany* this, void* parent, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);   // RET 0x1C; EAX = elem
//
// elem = 0x00460370(this, parent, 0, 0)        (__thiscall, RET 12; result kept in ESI)
// if (elem != 0) {
//     parent.vf155(elem, 0, 1);                 (slot 155 = [vt+0x26C])
//     elem.vf30(a2, a3);                        (slot 30  = [vt+0x78]; the original pushes a3 then a2, so a2 is the first argument)
//     elem.vf12();                              (slot 12  = [vt+0x30], no stack args)
//     elem.vf74(zero_extend(word this->0x70), 0, 0);        (slot 74  = [vt+0x128])
// }
// return elem;                                  (mov eax, esi)
// a4..a7 (the rest of the 7 stack dwords of RET 0x1C) are unused. Every vtable pointer is read right before its call, after the previous call returned.
// EAX AT THE RET: `mov eax, esi` = the 0x00460370 result in full (that callee writes EAX on every path, see ZAllocMany_vf105); virtual results are overwritten.
// Verified in the function lab (tests/lab/ZAllocMany_vf106.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf106(void* self, void* /*edx*/, void* parent, uint32_t a2, uint32_t a3, uint32_t /*a4*/, uint32_t /*a5*/, uint32_t /*a6*/, uint32_t /*a7*/) {
    const uint32_t elem = h2::callThis<uint32_t>(0x00460370, self, parent, 0u, 0u);
    if (elem != 0) {
        void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(elem));
        h2::vcall<void>(parent, 155, e, 0u, 1u);
        h2::vcall<void>(e, 30, a2, a3);
        h2::vcall<void>(e, 12);
        h2::vcall<void>(e, 74, static_cast<uint32_t>(rd<uint16_t>(self, 0x70)), 0u, 0u);
    }
    return elem;
}

} // namespace h2::impl
