// FUN_005675b0 -- 0x005675B0 -- (guardarbiter_if.cpp) clear the global dword 0x006B5884: `mov dword ptr [0x006B5884],0 ; ret`.
//
//   uint32_t FUN_005675b0(void);        // plain RET, ECX/EDX not read, no stack argument; EAX never written: the caller's EAX comes back (entryEax)
//
//   [0x006B5884] = 0;  return entryEax;
//
// Verified in the function lab (tests/lab/FUN_005675b0.cpp), the original called through lab::EaxThunk with a random entry EAX. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005675b0(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006B5884, 0u);
    return entryEax;
}

} // namespace h2::impl
