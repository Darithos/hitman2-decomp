// ZGEOM::vf054 -- 0x0042F5D0 -- A bare `ret 0x1C`: nothing is read or written and EAX is never written, so the CALLER's EAX comes back unchanged (hence `entryEax`). Seven stack dwords are popped.
//
//   uint32_t __thiscall ZGEOM_vf054(ZGEOM* this, uint32_t a0, ..., uint32_t a6);   // RET 0x1C (seven stack dwords, never read); EAX = caller's EAX
//
// EAX = entry EAX (never written).  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZGEOM_vf054.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf054(void* self, uint32_t entryEax, uint32_t /*a0*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/, uint32_t /*a6*/) {
    return entryEax;
}

} // namespace h2::impl
