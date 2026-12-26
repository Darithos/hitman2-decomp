// FUN_00410d90 -- 0x00410D90 -- vtable method (slot 0 of the class with vtable 0x0063BBFC; its only data xref): clears the dword at this+0x84; the one stack argument is ignored.
//
//   uint32_t __thiscall FUN_00410d90(void* this, uint32_t a1);   // RET 4; EAX = the CALLER's EAX on entry (the original never writes EAX)
//
// `mov dword ptr [ecx+0x84],0 ; ret 4`: EAX is untouched, so a caller reads its own EAX back (R1 entryEax: the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_00410d90.cpp), the full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00410d90(void* self, uint32_t entryEax, uint32_t /*a1*/) {
    h2::wr<uint32_t>(self, 0x84, 0u);
    return entryEax;
}

} // namespace h2::impl
