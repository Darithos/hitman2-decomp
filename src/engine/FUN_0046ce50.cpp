// FUN_0046ce50 -- 0x0046CE50 -- getter: return the dword at this+0x10 (`mov eax,[ecx+0x10] ; ret`).
// No direct caller: referenced only from vtables (data refs 0x00648130, 0x00661128, 0x006611A8); convention from the asm alone (ECX = this, no stack argument, plain RET).
//
//   uint32_t __thiscall FUN_0046ce50(void* this);        // plain RET; EAX = [this+0x10] (a full dword load)
//
// Verified in the function lab (tests/lab/FUN_0046ce50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046ce50(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x10);
}

} // namespace h2::impl
