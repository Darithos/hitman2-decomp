// ZMoveOnSpline vtable slot 6 -- 0x005922B0 -- load / serialise the object's state from a stream (the base-class part, a sub-object and then 36 fields), through the stream's operator>> helpers.
//
//   uint32_t __thiscall ZMoveOnSpline_vf006(ZMoveOnSpline* this, ZLoadGame* stream);        // RET 4; EAX = see below
//
// r = 0x0043F130(this, stream);                    // ZGROUP_vf006 (__thiscall, RET 4): the parent part
// if (AL(r) == 0) return r;                        // EAX = the callee's FULL result (the lab mock returns junk above AL): the original `ret`s without touching EAX
// 0x00597090(this->0x5C, stream);                  // __thiscall on the sub-object at this+0x5C (RET 4)
// 0x0042BDE0(stream, this+0xC4);                   // operator>>(int*)   : stream->vf6(ptr, 4)         \  every one is __thiscall(ECX = stream, 1 pointer argument, RET 4), `mov eax,esi` = returns the stream
// stream->vf6(this+0xC8, 4);                       // the virtual call on the stream itself: slot 6 (0x18), args (ptr, 4), RET 8
// 0x0042BDE0 +0xCC | 0x0042BE20 (bool*) +0xD0, +0xD1 | 0x0042BDE0 +0xD2, +0xD6, +0xDA, +0xDE
// 0x0042C010(stream, [this+0xE2]) , 0x0042C010(stream, [this+0xE6])    // operator>>(REFTAB*): the argument is the pointer VALUE stored in the object (unaligned dwords), not an address
// 0x0042BDE0 +0xEA ;  0x005CAA20(this+0xEE, stream) (__thiscall on this+0xEE, RET 4) ;  0x0042C0E0 +0x103 (resolving reader) ;  0x0042BEA0 (12 bytes) +0x107 ;  0x0042BEE0 (36 bytes) +0x113
// 0x0042BDE0 +0x137, +0x13B, +0x13F, +0x143 ;  0x0042BEE0 +0x147 ;  0x0042C0E0 +0x16B, +0x16F ;  0x0042BDE0 +0x173, +0x177, +0x17B, +0x17F, +0x183, +0x187, +0x18B, +0x18F, +0x193, +0xC0
// return (r & 0xFFFFFF00) | 1;                     // `mov al,1` after the last call: EAX = the result of the final 0x0042BDE0 call (the stream pointer, written in full by `mov eax,esi`) with AL = 1
//
// EAX AT THE RET: the early exit returns 0x0043F130's EAX unchanged; the normal exit returns (EAX of the last 0x0042BDE0 call & 0xFFFFFF00) | 1 -- a PARTIAL write, so the callee's full EAX matters.
// Callee-EAX audit: 0x0043F130 (ZGROUP_vf006) writes all of EAX on every path (its result is the 0x0043BC30 result or `mov eax,esi` then `mov al,1`), and all the operator>> helpers end in `mov eax,esi`
// (tools/audit_callee_eax.py: none leaky), so a plain call returns the same bits as the original; slot 6 of the stream (virtual: any class, 67 distinct targets) is never read for EAX here.
// No locals, no globals touched directly. Unchecked by the lab: the real callees (all mocked).
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t r = h2::callThis<uint32_t>(0x0043F130, self, stream);
    if (static_cast<uint8_t>(r) == 0u) return r;
    h2::callThis<uint32_t>(0x00597090, rdp(self, 0x5C), stream);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xC4);
    h2::vcall<uint32_t>(stream, 6, p + 0xC8, 4u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xCC);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0xD0);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0xD1);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xD2);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xD6);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xDA);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xDE);
    h2::callThis<uint32_t>(0x0042C010, stream, rd<uint32_t>(self, 0xE2));
    h2::callThis<uint32_t>(0x0042C010, stream, rd<uint32_t>(self, 0xE6));
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xEA);
    h2::callThis<uint32_t>(0x005CAA20, p + 0xEE, stream);
    h2::callThis<uint32_t>(0x0042C0E0, stream, p + 0x103);
    h2::callThis<uint32_t>(0x0042BEA0, stream, p + 0x107);
    h2::callThis<uint32_t>(0x0042BEE0, stream, p + 0x113);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x137);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x13B);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x13F);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x143);
    h2::callThis<uint32_t>(0x0042BEE0, stream, p + 0x147);
    h2::callThis<uint32_t>(0x0042C0E0, stream, p + 0x16B);
    h2::callThis<uint32_t>(0x0042C0E0, stream, p + 0x16F);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x173);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x177);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x17B);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x17F);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x183);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x187);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x18B);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x18F);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x193);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xC0);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
