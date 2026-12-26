// FUN_00583590 -- 0x00583590 -- returns the ADDRESS of a constant string in the exe's data (0x00695F64, "Sound_If": the interface's script name). Vtable slot 14 of the stored vtable
// 0x0065D9B0 (data reference 0x0065D9E8 only; no direct caller).
//
//   const char* __thiscall FUN_00583590(void* this);     // plain RET, no stack argument; ECX and EDX are never read; EAX = 0x00695F64 (all of EAX)
//
// Verified in the function lab (tests/lab/FUN_00583590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_00583590(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00695F64);
}

} // namespace h2::impl
