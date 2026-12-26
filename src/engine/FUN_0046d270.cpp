// FUN_0046d270 -- 0x0046D270 -- (vtable slots at 0x0064818C / 0x00661184 / 0x00661204, no direct caller) set the end pointer of a memory range from its start and a size:
// this->end = this->start + size.
//
//   uint32_t __thiscall FUN_0046d270(void* this, uint32_t size);     // RET 4; EAX = the sum (all of EAX)
//
//   r = [this+4] + size ;  [this+8] = r ;  return r ;          // `mov eax,[ecx+4] ; add eax,[esp+4] ; mov [ecx+8],eax ; ret 4`
//
// Verified in the function lab (tests/lab/FUN_0046d270.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046d270(void* self, void* /*edx*/, uint32_t size) {
    const uint32_t r = h2::rd<uint32_t>(self, 4) + size;
    h2::wr<uint32_t>(self, 8, r);
    return r;
}

} // namespace h2::impl
