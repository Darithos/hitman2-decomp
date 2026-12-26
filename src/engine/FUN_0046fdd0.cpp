// FUN_0046fdd0 -- 0x0046FDD0 -- ZTARGET getter: return the (unaligned) dword at this+0x39 (`mov eax,[ecx+0x39] ; ret`). Callers (0x00471267, 0x0047136D, 0x0047105F, 0x0048463C, 0x00464E70,
// 0x00481558, ...): `lea ecx,[obj+N] ; call` with nothing pushed.
//
//   uint32_t __thiscall FUN_0046fdd0(void* this);        // plain RET; EAX = [this+0x39] (a full dword load at an odd offset)
//
// Verified in the function lab (tests/lab/FUN_0046fdd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046fdd0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x39);
}

} // namespace h2::impl
