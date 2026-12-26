// FUN_004ef770 -- 0x004EF770 -- returns the ADDRESS of the global object at 0x0068C2D8 (`mov eax,0x68c2d8 ; ret`). Called directly from FUN_005315a0 (site 0x00531697, result stored to a local)
// and referenced from MapActionStrings (0x0056FA98).
//
//   void* __cdecl FUN_004ef770(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = 0x0068C2D8 (all of EAX)
//
//   return &g_0068C2D8;
//
// The global is only handed out as an address (h2::gaddr, no access), so the test declares nothing. Written as __fastcall(ecx, edx) with unused registers: identical for a plain call.
// Verified in the function lab (tests/lab/FUN_004ef770.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_004ef770(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x0068C2D8);
}

} // namespace h2::impl
