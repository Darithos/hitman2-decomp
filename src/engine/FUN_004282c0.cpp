// FUN_004282c0 -- 0x004282C0 -- read through 0x00428260: return the dword that 0x00428260(this, a1) points at (callers: GeomPtrToRef 0x0042839D, FUN_004264C0 0x004265A8, FUN_00428320 0x00428334).
//
//   uint32_t __thiscall FUN_004282c0(void* this, uint32_t a1);     // RET 4; EAX = *(uint32_t*)p (`mov eax,[eax]`, all of EAX)
//
//   p = 0x00428260(this /*ECX passed straight through*/, a1);     // __thiscall, RET 4, returns a pointer (it is dereferenced right away: null would crash the original as well)
//   return *p;
//
// Verified in the function lab (tests/lab/FUN_004282c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004282c0(void* self, void* /*edx*/, uint32_t a1) {
    void* const p = h2::callThis<void*>(0x00428260, self, a1);
    return h2::rd<uint32_t>(p, 0);
}

} // namespace h2::impl
