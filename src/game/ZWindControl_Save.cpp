// ZWindControl_Save -- 0x004B1850 -- save method of the wind-control class: clears bit 0x40 of this+8, then writes six fields of `this` to the stream argument.
//
//   uint32_t __thiscall ZWindControl_Save(ZWindControl* this, void* stream);          // RET 4; EAX = (result of the last call & 0xFFFFFF00) | 1
//
// this+8 &= 0xFFFFFFBF;
// 0x0042BFF0(stream, this+0x72)                       __thiscall, one stack argument (RET 4), returns the stream (its ECX)
// r = 0x0042BDC0(stream, this+0x76); 0x0042BDC0(r, this+0x7A)      chained: `(stream << a) << b`, each __thiscall with one stack argument (RET 4) that returns ECX in full EAX
// r = 0x0042BDC0(stream, this+0x7E); 0x0042BDC0(r, this+0x86)
// return `mov al,1`: only AL is written after the last call, so EAX = (that call's EAX & 0xFFFFFF00) | 1. 0x0042BDC0 ends `mov eax,esi` on its only path, so a plain call result is exact.
// The fields are re-read from `this` after each call, as in the original (the six dwords are read in the order +0x72, +0x7A, +0x76, then +0x86, +0x7E).
// Verified in the function lab (tests/lab/ZWindControl_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWindControl_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BFF0, stream, h2::rd<uint32_t>(self, 0x72));
    const uint32_t b = h2::rd<uint32_t>(self, 0x7A);
    const uint32_t a = h2::rd<uint32_t>(self, 0x76);
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDC0, stream, a);
    h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<void*>(static_cast<uintptr_t>(r1)), b);
    const uint32_t d = h2::rd<uint32_t>(self, 0x86);
    const uint32_t c2 = h2::rd<uint32_t>(self, 0x7E);
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BDC0, stream, c2);
    const uint32_t r4 = h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)), d);
    return (r4 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
