// FUN_00579ee0 -- 0x00579EE0 -- returns the ADDRESS of a constant string in the exe's data (0x00695F84, "Dialog_If"). Vtable data reference only (0x0065D8B8 = slot 14 of the vtable
// 0x0065D880 (Dialog_If) stored at 0x00579E9E / 0x00579F57; integration sk: corrected from "slot 32 of 0x0065D838", which ends at 0x0065D87C; no direct caller).
//
//   const char* __thiscall FUN_00579ee0(void* this);     // plain RET, no stack argument; ECX and EDX are never read; EAX = 0x00695F84 (all of EAX)
//
// Verified in the function lab (tests/lab/FUN_00579ee0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_00579ee0(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00695F84);
}

} // namespace h2::impl
