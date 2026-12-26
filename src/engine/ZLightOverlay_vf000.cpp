// ZLightOverlay vtable slot 0 -- 0x0047AE20 -- push the overlay's size (this+0x18) into the render-light object at this+0x8: as a 3-vector, as a scalar, and a zero 3-vector.
//
//   uint32_t __thiscall ZLightOverlay_vf000(ZLightOverlay* this);        // no stack arguments, plain RET; EAX = the result of the LAST call (0x005BBD00), see below
//
// The original's frame is 0x18 bytes = two 3-float vectors: v = {s, s, s} at the bottom and z = {0, 0, 0} above it, where s = the float at this+0x18 (loaded and stored with
// FLD m32 / FSTP m32, which turns a signalling NaN into a quiet one and raises the FPU's sticky flags: done with the same two instructions; the float is RE-READ from this+0x18
// every time the original does):
// 0x005BA9B0(ECX = *(this + 0x8), &v)               (__thiscall, RET 4: stores the 3-vector at +0x40..+0x48 of the object, clamps tiny components, sets flag 0x100000)
// 0x005BBCC0(ECX = *(this + 0x8), s')               (__thiscall, RET 4: s' = the float at this+0x18 read AGAIN (bits as FLD/FSTP leave them), passed by value on the stack; stores it at +0x4C)
// return 0x005BBD00(ECX = *(this + 0x8), &z)        (__thiscall, RET 4: stores the 3-vector at +0x30..+0x38 and sets flag 0x100000; its EAX stays in EAX at the RET)
// The object pointer is re-read from this+0x8 before each of the three calls.
//
// EAX AT THE RET: 0x005BBD00 starts with `mov eax,[esp+4]` and ends with `mov eax,[eax+8]` (the third float of the vector it was given, i.e. 0 here): it always writes the whole of
// EAX itself and never hands back the caller's EAX, so a plain call is enough (no preload thunk).
// Verified in the function lab (tests/lab/ZLightOverlay_vf000.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// float copy as the original does it: FLD m32 ; FSTP m32 (a signalling NaN comes out quieted; the FPU's sticky invalid / denormal flags are raised exactly as in the original)
__declspec(naked) uint32_t __stdcall ZLightOverlay_vf000_FldFst(uint32_t bits) {
    __asm {
        fld   dword ptr [esp + 4]
        fstp  dword ptr [esp + 4]
        mov   eax, [esp + 4]
        ret   4
    }
}
} // namespace

uint32_t __fastcall ZLightOverlay_vf000(void* self, void* /*edx*/) {
    uint32_t v[6];                                       // the original's whole frame (sub esp,0x18): v[0..2] = {s,s,s}, v[3..5] = {0,0,0}
    v[0] = ZLightOverlay_vf000_FldFst(rd<uint32_t>(self, 0x18));
    v[1] = ZLightOverlay_vf000_FldFst(rd<uint32_t>(self, 0x18));
    v[2] = ZLightOverlay_vf000_FldFst(rd<uint32_t>(self, 0x18));
    v[3] = 0u;
    v[4] = 0u;
    v[5] = 0u;
    h2::callThis<uint32_t>(0x005BA9B0, rdp(self, 0x8), &v[0]);
    h2::callThis<uint32_t>(0x005BBCC0, rdp(self, 0x8), ZLightOverlay_vf000_FldFst(rd<uint32_t>(self, 0x18)));
    return h2::callThis<uint32_t>(0x005BBD00, rdp(self, 0x8), &v[3]);
}

} // namespace h2::impl
