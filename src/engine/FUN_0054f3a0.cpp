// FUN_0054f3a0 -- 0x0054F3A0 -- optionsmenu.cpp: read three values from a source object (0x005C1430, a cursor that advances through packed values, ECX = a1) and store them in this+0xDC, +0xD8,
// +0xD4 (in that order), then hand the first one (this+0xDC, re-read) to 0x0054C7C0.
//
//   uint32_t __thiscall FUN_0054f3a0(void* this, void* a1);   // RET 4; EAX = the result of the last call (0x0054C7C0, which does `mov eax,[esp+4]` first: EAX = its argument = this+0xDC)
//
//   this[0xDC] = f(a1); this[0xD8] = f(a1); this[0xD4] = f(a1);     // f = 0x005C1430, __thiscall(ECX = a1), no stack argument, `mov eax,edx` at every exit (EAX written in full)
//   return g(this, this[0xDC]);                                       // g = 0x0054C7C0, __thiscall, RET 4, writes EAX before it returns (callee-EAX rule: nothing to preload)
//
// Verified in the function lab (tests/lab/FUN_0054f3a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0054f3a0(void* self, void* /*edx*/, void* a1) {
    h2::wr<uint32_t>(self, 0xDCu, h2::callThis<uint32_t>(0x005C1430u, a1));
    h2::wr<uint32_t>(self, 0xD8u, h2::callThis<uint32_t>(0x005C1430u, a1));
    h2::wr<uint32_t>(self, 0xD4u, h2::callThis<uint32_t>(0x005C1430u, a1));
    const uint32_t v = h2::rd<uint32_t>(self, 0xDCu);
    return h2::callThis<uint32_t>(0x0054C7C0u, self, v);
}

} // namespace h2::impl
