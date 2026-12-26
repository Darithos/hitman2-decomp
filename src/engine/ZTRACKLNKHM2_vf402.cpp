// ZTRACKLNKHM2::vf402 -- 0x005096A0 -- stores its stack argument at this+0x7A5 (unaligned dword) and returns it.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf402(ZTRACKLNKHM2* this, uint32_t value);   // RET 4
//
// EAX at the RET: the argument (mov eax,[esp+4] ; mov [ecx+0x7A5],eax): ALL of EAX is written = value.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf402.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf402(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x7A5, value);
    return value;
}

} // namespace h2::impl
