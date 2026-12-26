// ZActor_vf352 -- 0x00465660 -- stores its argument at this+0x513 (unaligned) and returns it in EAX (the value was loaded into EAX).
//
//   uint32_t __thiscall ZActor_vf352(void* this, uint32_t value);   // RET 4
//
// EAX at the ret: EAX = the stored value.
// Verified in the function lab (tests/lab/ZActor_vf352.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf352(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x513, value);
    return value;
}

} // namespace h2::impl
