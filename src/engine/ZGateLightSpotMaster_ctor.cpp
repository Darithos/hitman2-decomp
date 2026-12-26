// ZGateLightSpotMaster_ctor -- 0x004441D0 -- constructor: run the base constructor 0x00442E10 (ZGateLightSpot base ctor) with the three stack arguments passed through, set the vtable pointer
// (this+0x00 = 0x6435E0), then allocate a 0x1C-byte helper object with 0x004DFA10 and, when the allocation succeeded, construct it with 0x005ADE50 (this = the block, args 4, 0);
// this+0x1C = the 0x005ADE50 result (or 0 when the allocation failed). EAX = this.
//
//   uint32_t __thiscall ZGateLightSpotMaster_ctor(void* this, uint32_t a0, uint32_t a1, uint32_t a2);        // RET 12; EAX = this (ESI)
//
// callThis(0x00442E10, this, a0, a1, a2);                         // result ignored (RET 12)
// [this+0x00] = 0x6435E0;
// p = cdecl 0x004DFA10(0x1C);
// h = p ? thiscall 0x005ADE50(p, 4, 0) : 0;                      // RET 8; the callee writes EAX = ECX on its only path, so h == p in the game
// [this+0x1C] = h;   return this;
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZGateLightSpotMaster_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGateLightSpotMaster_ctor(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00442E10, self, a0, a1, a2);
    h2::wr<uint32_t>(self, 0x00, 0x6435E0u);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    uint32_t h = 0u;
    if (p != 0u) h = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 4u, 0u);
    h2::wr<uint32_t>(self, 0x1C, h);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
