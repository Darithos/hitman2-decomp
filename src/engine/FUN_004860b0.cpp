// FUN_004860b0 -- 0x004860B0 -- getter of the (unaligned) dword at this+6: `mov eax,[ecx+6] ; ret`.
//
//   uint32_t __thiscall FUN_004860b0(void* this);        // plain RET, no stack argument (vtable-only: referenced from the vtable at 0x0064B484, no direct caller); EAX = [this+6] (all of EAX)
//
// Verified in the function lab (tests/lab/FUN_004860b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004860b0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 6);
}

} // namespace h2::impl
