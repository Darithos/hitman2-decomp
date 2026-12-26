// FUN_005df4b0 -- 0x005DF4B0 -- size of a serialised record: ([this+8] - [this+4]) + 5 + size(this+0x10) + size(this+0x2C), where size(x) is 0x005EA420 (FUN_005ea420: [x+0x10] + 4*[x+8] - [x+0xC] + 9).
//
//   uint32_t __thiscall FUN_005df4b0(void* this);                  // plain RET, no stack argument; EAX = the sum (all of EAX: the last operation is `add eax,esi`)
//
//   esi = [this+8] - [this+4] + 5;                                  // both fields read before the first call
//   esi += 0x005EA420(this + 0x10);                                 // __thiscall, no stack argument, plain RET, writes all of EAX (`lea` + `add`)
//   return 0x005EA420(this + 0x2C) + esi;
// Callee-EAX: 0x005EA420 writes EAX in full on its only path; no preload thunk needed.
// Verified in the function lab (tests/lab/FUN_005df4b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall FUN_005df4b0(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t ecx = rd<uint32_t>(p, 4);
    uint32_t esi = rd<uint32_t>(p, 8);
    esi -= ecx;
    esi += 5u;
    esi += h2::callThis<uint32_t>(0x005EA420, p + 0x10);
    const uint32_t eax = h2::callThis<uint32_t>(0x005EA420, p + 0x2C);
    return eax + esi;
}

} // namespace h2::impl
