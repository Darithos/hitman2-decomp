// ZTRACKLNKHM2::vf391 -- 0x0050AAA0 -- stores its stack argument at this+0x75E (unaligned dword) and returns it.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf391(ZTRACKLNKHM2* this, uint32_t value);   // RET 4
//
// EAX at the RET: the argument (mov eax,[esp+4] ; mov [ecx+0x75E],eax): ALL of EAX is written = value.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf391.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf391(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x75E, value);
    return value;
}

} // namespace h2::impl
