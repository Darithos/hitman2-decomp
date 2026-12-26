// ZBOXSTDOBJ vtable slot 128 -- 0x0046B210 -- return the dword global 0x00686938.
//
//   uint32_t __thiscall ZBOXSTDOBJ_vf128(ZBOXSTDOBJ* this);     // RET; `this` is not used
//
// return g_00686938;                       // `mov eax,[0x00686938]; ret`: EAX = the full dword of the global (uint32_t)
//
// Global read: 0x00686938 (.data, 4 bytes, read only). Verified in the function lab (tests/lab/ZBOXSTDOBJ_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZBOXSTDOBJ_vf128(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x00686938);
}

} // namespace h2::impl
