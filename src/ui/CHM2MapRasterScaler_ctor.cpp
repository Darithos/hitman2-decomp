// CHM2MapRasterScaler constructor -- 0x0053E990 -- run the base (ZSTDOBJ-side) constructor 0x00455100 with the same three arguments, then set the vtable.
//
//   CHM2MapRasterScaler* __thiscall CHM2MapRasterScaler_ctor(CHM2MapRasterScaler* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00455100(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x0065AEA0                (vtable of CHM2MapRasterScaler)
// The store comes AFTER the base constructor call (it writes its own vtable 0x00646078 into the same dword). Returns this (`mov eax, esi`).
// Verified in the function lab (tests/lab/CHM2MapRasterScaler_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall CHM2MapRasterScaler_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x0065AEA0u);
    return self;
}

} // namespace h2::impl
