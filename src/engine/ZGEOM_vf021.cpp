// ZGEOM::vf021 -- 0x0043BAD0 -- mov eax,[esp+4]; mov dword ptr [eax],0; ret 4: stores a zero dword through the argument pointer and returns that pointer.
//
//   uint32_t __thiscall ZGEOM_vf021(ZGEOM* this, uint32_t* out);   // RET 4; returns out
//
// EAX = the argument pointer (all 32 bits).
// Verified in the function lab (tests/lab/ZGEOM_vf021.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf021(void* self, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0, 0u);        // mov dword ptr [eax],0
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
