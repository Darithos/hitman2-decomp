// FUN_005e5a80 -- 0x005E5A80 -- SDL serialised size of a record from its field table: pure dword arithmetic on this.
//
//   uint32_t __thiscall FUN_005e5a80(void* this);       // plain RET, no stack argument (one caller, 0x005E578B: `mov ecx,[edi+0x24] ; call`, EAX added to a size)
//
//   return [this+0x10] + [this+0x28] + [this+0x1C] + [this+4] - [this+0xC] - [this+0x24] - [this+0x18] - [this] + 4 ;     // 32-bit wrap-around, all of EAX
//
// Verified in the function lab (tests/lab/FUN_005e5a80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e5a80(void* self, void* /*edx*/) {
    const uint32_t edx = h2::rd<uint32_t>(self, 0x28);
    uint32_t eax = h2::rd<uint32_t>(self, 0x10);
    eax += edx;
    eax += h2::rd<uint32_t>(self, 0x1C);
    eax += h2::rd<uint32_t>(self, 4);
    eax -= h2::rd<uint32_t>(self, 0xC);
    eax -= h2::rd<uint32_t>(self, 0x24);
    eax -= h2::rd<uint32_t>(self, 0x18);
    eax -= h2::rd<uint32_t>(self, 0);
    eax += 4u;
    return eax;
}

} // namespace h2::impl
