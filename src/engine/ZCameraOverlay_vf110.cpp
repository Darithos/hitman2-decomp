// ZCameraOverlay vtable slot 110 -- 0x004480E0 -- property-stream reader: run the base read 0x00438BA0, read this object's fields from the stream, fix up two ints, scale four floats.
//
//   uint32_t __thiscall ZCameraOverlay_vf110(ZCameraOverlay* this, void* stream);       // RET 4; EAX = the dword at this+0x8C as READ (before the "0 -> 1" fix), see below
//
// 0x00438BA0(this, stream)                              (__thiscall RET 4: the base class read; result dead)
// then, all __thiscall on the stream (ECX = stream), (dest, count) on the stack, RET 8, results dead:
//   0x005C0260(this+0xBC, 1)    byte flag(s)               0x005C0150(this+0xA0, 3)    floats        0x005C0150(this+0xB8, 1)
//   0x005C0150(this+0xBD, 1)                               0x005C0460(this+0x88, 2)    ints          0x005C0150(this+0x90, 2)
//   0x005C0150(this+0x98, 2)                               0x005C0240(this+0x80, 1)    (a 5-byte `jmp 0x005C0460` stub: called through the stub, like the original)
// 0x005BF900(stream)                                    (__thiscall, no stack args; result dead)
// if (this->[0x88] == 0) this->[0x88] = 1;
// v = this->[0x8C];  if (v == 0) this->[0x8C] = 1;      (v is the value BEFORE the fix; it is the function's EAX)
// this->[0x90], [0x94], [0x98], [0x9C] *= (float at 0x00640838)    (degrees -> radians; each is FLD m32 / FMUL m32 / FSTP m32 in that order)
//
// EAX AT THE RET: v. `mov eax,[esi+0x8c]` is executed on both branches before the `test eax,eax`, nothing writes EAX afterwards (the x87 code and the POPs leave it), and
// EAX is NOT any callee's result (0x005BF900 and 0x005C0260 are leaky callees, but their results are dead here), so no preload thunk is needed.
// The four FLD/FMUL/FSTP triples run as inline x87 so that a signalling NaN (FLD m32 quiets it) and the live precision control behave exactly as in the original.
// Verified in the function lab (tests/lab/ZCameraOverlay_vf110.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCameraOverlay_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00438BA0, self, stream);
    h2::callThis<uint32_t>(0x005C0260, stream, o + 0xBC, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0xA0, 3u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0xB8, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0xBD, 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, o + 0x88, 2u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0x90, 2u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0x98, 2u);
    h2::callThis<uint32_t>(0x005C0240, stream, o + 0x80, 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    if (rd<uint32_t>(self, 0x88) == 0) wr<uint32_t>(self, 0x88, 1u);
    const uint32_t v = rd<uint32_t>(self, 0x8C);
    if (v == 0) wr<uint32_t>(self, 0x8C, 1u);
    __asm {
        mov  esi, o
        fld  dword ptr [esi + 0x90]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x90]
        fld  dword ptr [esi + 0x94]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x94]
        fld  dword ptr [esi + 0x98]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x98]
        fld  dword ptr [esi + 0x9C]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x9C]
    }
    return v;
}

} // namespace h2::impl
