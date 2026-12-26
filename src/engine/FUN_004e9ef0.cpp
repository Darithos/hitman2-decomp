// FUN_004e9ef0 -- 0x004E9EF0 -- getter of a global dword: `mov eax,[0x0068BEA4] ; ret` (blankscreencamera.cpp).
//
//   uint32_t __thiscall FUN_004e9ef0(void);        // plain RET, no stack argument, ECX not read; EAX = the whole dword
//
// Verified in the function lab (tests/lab/FUN_004e9ef0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004e9ef0(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068BEA4);
}

} // namespace h2::impl
