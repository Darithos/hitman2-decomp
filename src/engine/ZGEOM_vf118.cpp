// ZGEOM_vf118 -- 0x0047E180 -- does nothing (a bare RET 8).
//
//   uint32_t __thiscall ZGEOM_vf118(void* this, uint32_t a1, uint32_t a2);   // RET 0x8
//
// EAX at return: EAX is never written: it is the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX for functions whose second parameter is named entryEax).
// The 2 stack arguments popped by the RET, never read.
// Verified in the function lab (tests/lab/ZGEOM_vf118.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGEOM_vf118(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    return entryEax;
}

} // namespace h2::impl
