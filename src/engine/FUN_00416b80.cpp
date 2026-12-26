// FUN_00416b80 -- 0x00416B80 -- cconfiguration.cpp (module guess): serialise this into a stream: the base part through 0x00413E30, then the
// two dwords +0x1FA0 / +0x1FA4 through the stream's 0x0042BE40. A virtual method (the table at 0x0063BEC0 holds it; no direct caller), census r1225
// (no Ghidra function).
//
//   uint32_t __thiscall FUN_00416b80(void* this, void* stream);   // RET 4; reads ECX first (this, kept in ESI)
//
//   0x00413E30(this, stream) ;                                // __thiscall, RET 4 (reads ECX first); its EAX is overwritten
//   return 0x0042BE40(stream, [this+0x1FA0], [this+0x1FA4]) ; // __thiscall, RET 8 (reads ECX first); both fields read after the first call
//                                                             // (+0x1FA4 is loaded first; no call in between, so the order is invisible)
// EAX AT THE RET: the result of 0x0042BE40, which writes all of EAX on its only path (`mov eax,esi` = its this) before `ret 8`: no preload needed.
// Verified in the function lab (tests/lab/FUN_00416b80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00416b80(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00413E30, self, stream);
    const uint32_t hi = h2::rd<uint32_t>(self, 0x1FA4);
    const uint32_t lo = h2::rd<uint32_t>(self, 0x1FA0);
    return h2::callThis<uint32_t>(0x0042BE40, stream, lo, hi);
}

} // namespace h2::impl
