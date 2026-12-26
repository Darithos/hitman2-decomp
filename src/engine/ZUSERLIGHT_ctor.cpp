// ZUSERLIGHT constructor -- 0x00443910 -- run the base (ZLIGHT) constructor 0x00442970 with the same three arguments, then set the ZUSERLIGHT vtable.
//
//   ZUSERLIGHT* __thiscall ZUSERLIGHT_ctor(ZUSERLIGHT* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00442970(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00642AC0                (vtable; the store comes AFTER the base constructor call, which writes the base vtable itself)
// return this;                           (`mov eax, esi` after the store: the callee's result is overwritten)
//
// Verified in the function lab (tests/lab/ZUSERLIGHT_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZUSERLIGHT_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00442970, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00642AC0u);
    return self;
}

} // namespace h2::impl
