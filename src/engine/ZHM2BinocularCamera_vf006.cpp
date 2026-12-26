// ZHM2BinocularCamera vtable slot 6 -- 0x004EBFA0 -- load the camera from a save stream: the base camera load 0x00435940, then the binocular fields (+0x1C6 .. +0x1D4), then 0x004EBB10.
//
//   uint32_t __thiscall ZHM2BinocularCamera_vf006(ZHM2BinocularCamera* this, void* stream);   // RET 4; EAX: see below (AL = 1 on success, the base load's result when it failed)
//
// r = 0x00435940(this, stream)                 -- __thiscall, 1 stack arg (RET 4; ZCAMERA slot 6, the base load)
// if (AL(r) == 0) return r;                    -- EAX = the whole base-load result (AL = 0, bits 8..31 as the callee left them)
// 0x0042BE20(stream, this + 0x1C6)             -- operator>>(bool*):  __thiscall on the stream, 1 stack arg (RET 4); result ignored
// 0x0042BE20(stream, this + 0x1C7)             -- bool
// 0x0042BDE0(stream, this + 0x1C8)             -- operator>>(int*)
// s = 0x0042BDE0(stream, this + 0x1CC)         -- the result of an operator>> is its `this` (the stream): it is the ECX of the NEXT call, not re-read from the variable
// 0x0042BDE0(s, this + 0x1D0)
// 0x0042BEE0(stream, this + 0x1D4)             -- operator>>(float*)
// r = 0x004EBB10(this)                         -- __thiscall, no stack args, plain RET (stores 0x43F00000 at +0x192 and +0x196 and leaves it in EAX)
// return (r & 0xFFFFFF00) | 1                  -- `mov al,1` after the last call: bits 8..31 are the result of 0x004EBB10 (= 0x43F00000, so the real value is 0x43F00001)
//
// EAX AT THE RET: the success path is `(0x004EBB10 result & 0xFFFFFF00) | 1`; 0x004EBB10 writes all of EAX (`mov eax,0x43F00000`, then no EAX write), so the real value is
// 0x43F00001; we take it from the call result instead of hard-coding it. The failure path returns the 0x00435940 result in full; 0x00435940 never hands back the EAX it was entered
// with (its exits are 0x0043BC30's result, which ends in `mov al,1` after loads, and `mov al,1` after the stream pointer returned by operator>>; read in decomp/lab), so no entry-EAX
// preload is needed. The function never returns bool: callers may read the upper bits.
// Verified in the function lab (tests/lab/ZHM2BinocularCamera_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2BinocularCamera_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = h2::callThis<uint32_t>(0x00435940, self, stream);
    if ((base & 0xFFu) == 0u) return base;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1C6);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1C7);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1C8);
    const uint32_t s = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1CC);
    h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<void*>(static_cast<uintptr_t>(s)), p + 0x1D0);
    h2::callThis<uint32_t>(0x0042BEE0, stream, p + 0x1D4);
    const uint32_t r = h2::callThis<uint32_t>(0x004EBB10, self);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
