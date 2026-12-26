// FUN_00580290 -- 0x00580290 -- zero the Scene script interface singleton pointer: [0x006B5E64] = 0. Called as a free function (no argument, ECX never read) from FUN_00579720
// (0x0057972F) and FUN_00580180 (0x005801A5).
//
//   uint32_t __thiscall FUN_00580290(<ECX never read>);     // plain RET, no stack argument
//
// [0x006B5E64] = 0;
// EAX AT THE RET (ENTRY-EAX): the function never writes EAX, so the original returns the CALLER's EAX unchanged: `entryEax` (the hook stub copies the caller's EAX into EDX) is returned.
// Global written: 0x006B5E64. Verified in the function lab (tests/lab/FUN_00580290.cpp), the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00580290(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006B5E64, 0u);
    return entryEax;
}

} // namespace h2::impl
