// FUN_0056c9f0 -- 0x0056C9F0 -- clear a global: `mov dword ptr [0x006B595C],0 ; ret` (hm2scriptfactory.cpp).
//
//   uint32_t __thiscall FUN_0056c9f0(void);       // plain RET, no stack argument, ECX not read (callable as thiscall or cdecl: no direct caller found by the prep)
//
//   [0x006B595C] = 0;
//   return EAX unchanged                          // the function never writes EAX: `entryEax` (the hook stub copies the caller's EAX into EDX)
//
// Verified in the function lab (tests/lab/FUN_0056c9f0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0056c9f0(void* /*self*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006B595C, 0u);
    return entryEax;
}

} // namespace h2::impl
