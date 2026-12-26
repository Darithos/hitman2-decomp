// FUN_005800f0 -- 0x005800F0 -- returns the ADDRESS of a constant string in the exe's data (0x00695F70, "Scene_If": the interface's script name). Vtable slot 14 of the stored vtable
// 0x0065D968 (data reference 0x0065D9A0 only; no direct caller).
//
//   const char* __thiscall FUN_005800f0(void* this);     // plain RET, no stack argument; ECX and EDX are never read; EAX = 0x00695F70 (all of EAX)
//
// Verified in the function lab (tests/lab/FUN_005800f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005800f0(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00695F70);
}

} // namespace h2::impl
