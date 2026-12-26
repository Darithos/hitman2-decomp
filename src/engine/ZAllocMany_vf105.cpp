// ZAllocMany vtable slot 105 -- 0x00460410 -- fetch an element for `parent` from this object's pool (0x00460370) and, when there is one, initialise it
// (vf12, vf74(this->0x70 as a word, 0, 0)) and hand it over to `parent` (parent.vf155(elem, 0, 1)). Returns the element (or 0).
//
//   uint32_t __thiscall ZAllocMany_vf105(ZAllocMany* this, void* parent, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = elem (the 0x00460370 result)
//
// elem = 0x00460370(this, parent, 0, 0)        (__thiscall, RET 12; result kept in ESI)
// if (elem != 0) {
//     elem.vf12();                              (slot 12  = [vt+0x30], no stack args; result ignored)
//     elem.vf74(zero_extend(word this->0x70), 0, 0);        (slot 74  = [vt+0x128]; the vtable pointer of elem is re-read after vf12, the word at +0x70 is read after vf12)
//     parent.vf155(elem, 0, 1);                 (slot 155 = [vt+0x26C]; the vtable pointer of parent is read right before the call)
// }
// return elem;                                  (mov eax, esi)
// The 5 stack arguments (RET 0x14) are only used for `parent` (the first); a2..a5 are ignored by the original.
// EAX AT THE RET: `mov eax, esi` = the 0x00460370 result in full. 0x00460370 writes EAX on every path before its RET (mov eax,[esi+0x60] first; either the result of its last
// call or xor eax,eax), so the caller's EAX never leaks into it and a plain callThis is exact. The virtual callee results are overwritten by that `mov eax, esi`.
// Verified in the function lab (tests/lab/ZAllocMany_vf105.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf105(void* self, void* /*edx*/, void* parent, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/) {
    const uint32_t elem = h2::callThis<uint32_t>(0x00460370, self, parent, 0u, 0u);
    if (elem != 0) {
        void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(elem));
        h2::vcall<void>(e, 12);
        h2::vcall<void>(e, 74, static_cast<uint32_t>(rd<uint16_t>(self, 0x70)), 0u, 0u);
        h2::vcall<void>(parent, 155, e, 0u, 1u);
    }
    return elem;
}

} // namespace h2::impl
