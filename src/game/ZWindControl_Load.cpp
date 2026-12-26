// ZWindControl_Load -- 0x004B18B0 -- load method of the wind-control class: clears bit 0x40 of this+8, then reads six fields of `this` from the stream argument.
//
//   uint32_t __thiscall ZWindControl_Load(ZWindControl* this, void* stream);          // RET 4; EAX = (result of the last call & 0xFFFFFF00) | 1
//
// this+8 &= 0xFFFFFFBF;
// 0x0042C010(stream, this[0x72])                      __thiscall, one stack argument (RET 4); the VALUE of this+0x72 is passed
// r = 0x0042BDE0(stream, this+0x76 /*address*/); 0x0042BDE0(r, this+0x7A)      chained `(stream >> &a) >> &b`, __thiscall with one stack argument (RET 4), returns ECX in full EAX
// r = 0x0042BDE0(stream, this+0x7E); 0x0042BDE0(r, this+0x86)
// return `mov al,1` after the last call: EAX = (that call's EAX & 0xFFFFFF00) | 1 (0x0042BDE0 ends `mov eax,esi`, so a plain call result is exact).
// Verified in the function lab (tests/lab/ZWindControl_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWindControl_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042C010, stream, h2::rd<uint32_t>(self, 0x72));
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x76);
    h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<void*>(static_cast<uintptr_t>(r1)), p + 0x7A);
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x7E);
    const uint32_t r4 = h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<void*>(static_cast<uintptr_t>(r3)), p + 0x86);
    return (r4 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
