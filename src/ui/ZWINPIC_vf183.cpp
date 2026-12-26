// ZWINPIC_vf183 -- 0x004C4BA0 -- stores the byte 1 at this+0x84 (the stack argument is popped but never read).
//
//   void __thiscall ZWINPIC_vf183(void* this, uint32_t /*unused*/);   // RET 4
//
// EAX at the RET: NEVER WRITTEN: the CALLER's EAX on entry (`mov byte ptr [ecx+0x84],1` does not touch EAX) -> `entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/ZWINPIC_vf183.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINPIC_vf183(void* self, uint32_t entryEax, uint32_t /*unused stack arg*/) {
    wr<uint8_t>(self, 0x84, static_cast<uint8_t>(1));
    return entryEax;
}

} // namespace h2::impl
