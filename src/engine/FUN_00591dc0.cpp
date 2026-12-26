// FUN_00591dc0 -- 0x00591DC0 -- (car.cpp) reset the iterator: this+4 = this+0, this+0xC = 0.
//
//   uint32_t __thiscall FUN_00591dc0(void* this);        // plain RET, no stack argument; EAX = [this+0] (`mov eax,[ecx]`, all of EAX)
//
//   eax = [this];  [this+4] = eax;  [this+0xC] = 0;  return eax;
//
// Verified in the function lab (tests/lab/FUN_00591dc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00591dc0(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 4, v);
    h2::wr<uint32_t>(self, 0xC, 0u);
    return v;
}

} // namespace h2::impl
