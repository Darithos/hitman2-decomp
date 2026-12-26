// ZWinGfxHandler vtable slot 180 -- 0x004BC820 -- returns the dword global 0x0068AD1C.
//
//   uint32_t __thiscall ZWinGfxHandler_vf180(ZWinGfxHandler* this);   // RET; `this` is not used
//
// return *(uint32_t*)0x0068AD1C;          // mov eax,[0x0068AD1C]; ret -- the full dword is the result
// Global read: 0x0068AD1C (r, 4 bytes, value). Verified in the function lab (tests/lab/ZWinGfxHandler_vf180.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZWinGfxHandler_vf180(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068AD1C);
}

} // namespace h2::impl
