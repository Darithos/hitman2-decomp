// ZLNKWHANDS_vf294 -- 0x00484620 -- clear the byte at this+0x40D.
//
//   uint32_t __thiscall ZLNKWHANDS_vf294(void* this);                       // RET; EAX is NEVER written: it is the CALLER's EAX on entry
//
// EAX at the RET: the original is `mov byte ptr [ecx+0x40D],0 ; ret`, it never touches EAX, so the result is `entryEax` (the hook stub copies the caller's
// EAX into EDX for functions whose second parameter is named entryEax).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf294.cpp): full EAX against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf294(void* self, uint32_t entryEax) {
    wr<uint8_t>(self, 0x40D, 0);
    return entryEax;
}

} // namespace h2::impl
