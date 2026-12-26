// ZGEOM vtable slot 45 -- 0x0043BAE0 -- return the dword at +0x10 of the object that +0x10 points to (0 if that pointer is null).
// 
//   uint32_t __thiscall ZGEOM_vf045(ZGEOM* this);                            // RET
//
// Verified in the function lab (tests/lab/ZGEOM_vf045.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf045(void* self, void* /*edx*/) {
    void* inner = rdp(self, 0x10);
    return inner ? rd<uint32_t>(inner, 0x10) : 0;
}

} // namespace h2::impl
