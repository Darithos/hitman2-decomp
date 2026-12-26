// ZBoxPrimitive vtable slot 110 -- 0x0044BEB0 -- read the box from a property stream: base read, three floats into +0x18/+0x1C/+0x20, stream post-step, then virtual slot 46 with 1.
//
//   uint32_t __thiscall ZBoxPrimitive_vf110(ZBoxPrimitive* this, void* stream);     // RET 4; EAX = the result of the virtual call (this.vf46(1))
//
// 0x0047E340(this, stream)               (__thiscall, 1 stack arg; the 3-byte stub `ret 4` = ZGEOM slot 4; result ignored)
// 0x005C0150(stream, this + 0x18, 1)     (__thiscall on the stream, 2 stack args, RET 8; reads one value into the pointer; result ignored)
// 0x005C0150(stream, this + 0x1C, 1)
// 0x005C0150(stream, this + 0x20, 1)
// 0x005BF900(stream)                     (__thiscall on the stream, no stack args; result ignored: it is overwritten by `mov eax,[esi]` and the virtual call)
// return this.vf46(1)                    (call [vtable + 0xB8], __thiscall, 1 stack arg; the vtable pointer is read AFTER the stream calls; result stays in EAX)
//
// EAX AT THE RET: the vf46 result. ZBoxPrimitive's slot 46 is 0x0043D240, which loads `mov eax,[ecx+0x14]` before its first branch, i.e. it always writes the whole EAX
// (so the plain virtual call is exact even though the original's EAX at the call is the vtable pointer). 0x005BF900 CAN return without writing EAX
// (see ZItemAmmo_vf110), but here its result is discarded, so no thunk is needed. Only ZBoxPrimitive's vtable (slot 110) holds this function (data/vtables_raw.json).
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoxPrimitive_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<void>(0x0047E340, self, stream);
    h2::callThis<void>(0x005C0150, stream, static_cast<void*>(p + 0x18), 1u);
    h2::callThis<void>(0x005C0150, stream, static_cast<void*>(p + 0x1C), 1u);
    h2::callThis<void>(0x005C0150, stream, static_cast<void*>(p + 0x20), 1u);
    h2::callThis<void>(0x005BF900, stream);
    return h2::vcall<uint32_t>(self, 46, 1u);
}

} // namespace h2::impl
