// FUN_00583730 -- 0x00583730 -- zero a script interface singleton pointer (twin of FUN_00580290): [0x006B5F34] = 0. Called as a free function (no argument, ECX never read) from FUN_00579720
// (0x00579734) and FUN_00583620 (0x00583645).
//
//   uint32_t __thiscall FUN_00583730(<ECX never read>);     // plain RET, no stack argument
//
// [0x006B5F34] = 0;
// EAX AT THE RET (ENTRY-EAX): the function never writes EAX, so the original returns the CALLER's EAX unchanged: `entryEax` (the hook stub copies the caller's EAX into EDX) is returned.
// Global written: 0x006B5F34. Verified in the function lab (tests/lab/FUN_00583730.cpp), the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00583730(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006B5F34, 0u);
    return entryEax;
}

} // namespace h2::impl
