// FUN_005dc560 -- 0x005DC560 -- assign an integer to the script value cell: [this] = *a1 (raw dword), tag = 1 (int); returns a1.
//
//   uint32_t __thiscall FUN_005dc560(void* this, const uint32_t* a1);   // RET 4; callers 0x005DA28B, 0x005DA340, 0x005DA433, 0x005DA53A, 0x005DA560 (`mov ecx,eax ; call`)
//
//   edx = *a1 ; [this] = edx ; (byte)[this+4] = 1 ;                  // a raw dword copy (integer moves, no FPU)
//   return a1 ;                                                      // EAX = the argument pointer
//
// Verified in the function lab (tests/lab/FUN_005dc560.cpp, including a1 == this). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc560(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a1)), 0);
    h2::wr<uint32_t>(self, 0, v);
    h2::wr<uint8_t>(self, 4, 1u);
    return a1;
}

} // namespace h2::impl
