// FUN_005dc580 -- 0x005DC580 -- assign a float to the script value cell: [this] = *a1 (raw dword, no FPU), tag = 2 (float); returns a1.
//
//   uint32_t __thiscall FUN_005dc580(void* this, const uint32_t* a1);   // RET 4; callers 0x005D9B8C, 0x005D9C2E, 0x005DA2E2, 0x005DA3D5, 0x005DA491, 0x005DA4B5 (`mov ecx,eax ; call`)
//
//   edx = *a1 ; [this] = edx ; (byte)[this+4] = 2 ;                  // integer moves: a signalling-NaN float is copied bit for bit
//   return a1 ;                                                      // EAX = the argument pointer
//
// Verified in the function lab (tests/lab/FUN_005dc580.cpp, including a1 == this). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc580(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a1)), 0);
    h2::wr<uint32_t>(self, 0, v);
    h2::wr<uint8_t>(self, 4, 2u);
    return a1;
}

} // namespace h2::impl
