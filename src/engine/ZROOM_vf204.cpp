// ZROOM::vf204 -- 0x0044E7B0 -- stores its stack argument at this+0xA3 (unaligned dword) and returns it.
//
//   uint32_t __thiscall ZROOM_vf204(ZROOM* this, uint32_t value);   // RET 4
//
// EAX at the RET: the argument (mov eax,[esp+4] ; mov [ecx+0xA3],eax): ALL of EAX is written = value.
// Verified in the function lab (tests/lab/ZROOM_vf204.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_vf204(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0xA3, value);
    return value;
}

} // namespace h2::impl
