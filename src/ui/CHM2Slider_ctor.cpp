// CHM2Slider constructor -- 0x00534440 -- run the base (ZSlider) constructor 0x004C2EF0 with the same three arguments, then set the CHM2Slider vtable and a vtable-like dword at +0xE9.
//
//   CHM2Slider* __thiscall CHM2Slider_ctor(CHM2Slider* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x004C2EF0(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0xE9 = 0x0065A404                (UNALIGNED dword store at +0xE9, overwritten by the third store below)
// this->0x00 = 0x0065A420                (vtable of CHM2Slider)
// this->0xE9 = 0x0065A410                (the final value of the dword at +0xE9)
// All stores come AFTER the base constructor call. The first +0xE9 store is dead (nothing reads it before the third store replaces it), so the compiler may drop it;
// the resulting memory and the order of the visible writes are the same. Returns this (`mov eax, esi`).
// Verified in the function lab (tests/lab/CHM2Slider_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall CHM2Slider_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004C2EF0, self, a1, a2, a3);
    wr<uint32_t>(self, 0xE9, 0x0065A404u);
    wr<uint32_t>(self, 0x00, 0x0065A420u);
    wr<uint32_t>(self, 0xE9, 0x0065A410u);
    return self;
}

} // namespace h2::impl
