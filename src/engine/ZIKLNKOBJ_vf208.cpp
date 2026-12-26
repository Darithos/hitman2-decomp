// ZIKLNKOBJ_vf208 -- 0x00471620 -- clears bit 17 (0x20000) of the (unaligned) dword at this+0x105.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf208(void* this);   // RET
//
// EAX at return: EAX is never written: it is the CALLER's EAX on entry -> `entryEax`.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf208.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZIKLNKOBJ_vf208(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) & 0xFFFDFFFFu);
    return entryEax;
}

} // namespace h2::impl
