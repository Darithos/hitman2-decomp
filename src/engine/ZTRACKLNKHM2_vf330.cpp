// ZTRACKLNKHM2::vf330 -- 0x0050AC90 -- ignores its stack argument and returns 999 (0x3E7).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf330(ZTRACKLNKHM2* this, uint32_t /*unused, popped by RET 4*/);   // RET 4
//
// EAX at the RET: 0x3E7 (mov eax,0x3E7): ALL of EAX is written. The stack argument is never read but IS popped (RET 4), so it is a parameter.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf330.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf330(void* /*self*/, void* /*edx*/, uint32_t /*unused*/) {
    return 0x3E7u;
}

} // namespace h2::impl
