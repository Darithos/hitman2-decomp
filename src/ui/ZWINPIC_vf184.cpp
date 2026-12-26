// ZWINPIC_vf184 -- 0x004C4BB0 -- stores the byte 0 at this+0x84.
//
//   void __thiscall ZWINPIC_vf184(void* this);   // RET
//
// EAX at the RET: NEVER WRITTEN: the CALLER's EAX on entry (`mov byte ptr [ecx+0x84],0` does not touch EAX) -> `entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/ZWINPIC_vf184.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINPIC_vf184(void* self, uint32_t entryEax) {
    wr<uint8_t>(self, 0x84, static_cast<uint8_t>(0));
    return entryEax;
}

} // namespace h2::impl
