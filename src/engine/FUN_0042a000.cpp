// FUN_0042a000 -- 0x0042A000 -- getter: the unaligned dword at this+0x1D (vtable slots: data references 0x0063F618 and 0x0063F644, no direct caller).
//
//   uint32_t __thiscall FUN_0042a000(void* this);                 // plain RET, no stack argument; EAX = [this+0x1D], all of EAX (`mov eax,[ecx+0x1d]`)
//
// Verified in the function lab (tests/lab/FUN_0042a000.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042a000(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x1d);
}

} // namespace h2::impl
