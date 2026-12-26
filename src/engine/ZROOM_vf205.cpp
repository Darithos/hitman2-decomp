// ZROOM::vf205 -- 0x0044E7C0 -- returns the dword at this+0xA3 (unaligned field).
//
//   uint32_t __thiscall ZROOM_vf205(ZROOM* this);                // RET (no stack arguments)
//
// EAX at the RET: the loaded dword (mov eax,[ecx+0xA3]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZROOM_vf205.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_vf205(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xA3);
}

} // namespace h2::impl
