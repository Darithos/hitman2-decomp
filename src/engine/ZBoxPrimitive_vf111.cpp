// ZBoxPrimitive vtable slot 111 -- 0x0044BE70 -- copy from another box: base copy first, then the 3 half-extent dwords at +0x18/+0x1C/+0x20, then virtual slot 46 with 1.
//
//   uint32_t __thiscall ZBoxPrimitive_vf111(ZBoxPrimitive* this, const ZBoxPrimitive* other);   // RET 4; EAX = the result of the virtual call (this.vf46(1))
//
// 0x0043C870(this, other)                (__thiscall, 1 stack arg; the 5-byte stub `mov eax,[ecx]; jmp [eax+0x4C]` = the base copy, virtual slot 19; result ignored)
// this[0x18] = other[0x18]; this[0x1C] = other[0x1C]; this[0x20] = other[0x20]        (raw dword moves, in this order: load, store, load, store, load, store)
// return this.vf46(1)                    (call [vtable + 0xB8], __thiscall, 1 stack arg; the vtable pointer is read AFTER the copies; the result stays in EAX at the RET)
//
// The sources are read AFTER the base copy ran (it may change `other`), and the stores are interleaved with the loads exactly as in the original, so an `other`
// that overlaps `this` gives the same bytes.
// EAX AT THE RET: the vf46 result. ZBoxPrimitive's slot 46 is 0x0043D240, which loads `mov eax,[ecx+0x14]` before its first branch, i.e. it always writes the whole EAX
// (no entry-EAX dependence, so the plain virtual call is exact; the original's EAX at the call is the vtable pointer, which that target overwrites). Only ZBoxPrimitive's vtable (slot 111) holds this function (data/vtables_raw.json).
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf111.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoxPrimitive_vf111(void* self, void* /*edx*/, const void* other) {
    h2::callThis<void>(0x0043C870, self, other);
    const uint32_t a = rd<uint32_t>(other, 0x18);
    wr<uint32_t>(self, 0x18, a);
    const uint32_t b = rd<uint32_t>(other, 0x1C);
    wr<uint32_t>(self, 0x1C, b);
    const uint32_t d = rd<uint32_t>(other, 0x20);
    wr<uint32_t>(self, 0x20, d);
    return h2::vcall<uint32_t>(self, 46, 1u);
}

} // namespace h2::impl
