// ZHM2BinocularCamera vtable slot 5 -- 0x004EBF20 -- write the object's state to a save game stream: the ZCAMERA part first, then two bytes, three ints and one 36-byte float block.
//
//   uint32_t __thiscall ZHM2BinocularCamera_vf005(ZHM2BinocularCamera* this, ZSaveGame* stream);     // RET 4; RETURNS EAX (callers test AL, see below)
//
// r0 = 0x00435730(this, stream)                              (__thiscall, RET 4: ZCAMERA_vf005, the base-class write)
// if (AL(r0) == 0) return r0;                                (EAX = the callee's result in full)
// 0x0042BE00(stream, (uint32_t)this->0x1C6 /*byte*/);  0x0042BE00(stream, (uint32_t)this->0x1C7 /*byte*/);        (operator<<(bool): __thiscall, RET 4, returns `this` = the stream)
// 0x0042BDC0(stream, this->0x1C8);                                                                                 (operator<<(int): __thiscall, RET 4, returns `this`)
// d = this->0x1D0;  m = this->0x1CC;                         (BOTH read before the first of the next two calls)
// r1 = 0x0042BDC0(stream, m);  0x0042BDC0(r1, d);            (chained << : the second call's `this` is the result of the first one, its argument is the earlier-read d;
//                                                             the original pushes d and m together, the callee pops only m and the leftover d is the second call's argument)
// r5 = 0x0042BEC0(stream, this + 0x1D4);                     (operator<<(float*): 0x24 bytes)
// return (r5 & 0xFFFFFF00) | 1;                              (`mov al,1`: only AL is written, bits 8..31 stay what the last call returned)
//
// EAX AUDIT: (1) early exit: EAX = r0 in full (the original does not touch EAX between the call and the RET). 0x00435730 itself only ever ends in `mov al,1` after a 0x0042BDC0 call
//   (its own early exit after 0x0043BBF0 needs AL == 0, but 0x0043BBF0 always ends in `mov al,1`), so in the real game AL(r0) is always 1 and this exit is unreachable; the result of 0x00435730
//   does not depend on the EAX it is entered with (0x0042BDC0 writes EAX = ECX unconditionally), so no preload is needed. (2) main exit: 0x0042BEC0 writes EAX = ECX (`mov eax,esi`) on its only path
//   independent of its entry EAX, and 0x0042BDC0 / 0x0042BE00 do the same (read in decomp/lab/0042BDC0.asm, 0042BE00.asm, 0042BEC0.asm) -> no preload thunks anywhere; the upper 24 bits
//   of the returned EAX are the upper 24 bits of the stream pointer (the last callee returns its `this`) and are reproduced from the real call result.
// The function never returns the caller's entry EAX: no entryEax parameter.
// Verified in the function lab (tests/lab/ZHM2BinocularCamera_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2BinocularCamera_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x00435730, self, stream);
    if ((r0 & 0xFFu) == 0u) return r0;
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x1C6)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x1C7)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1C8));
    const uint32_t d = rd<uint32_t>(self, 0x1D0);
    const uint32_t m = rd<uint32_t>(self, 0x1CC);
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDC0, stream, m);
    h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r1)), d);
    const uint32_t r5 = h2::callThis<uint32_t>(0x0042BEC0, stream, static_cast<uint8_t*>(self) + 0x1D4);
    return (r5 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
