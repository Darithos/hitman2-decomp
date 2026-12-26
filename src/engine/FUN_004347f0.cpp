// FUN_004347f0 -- 0x004347F0 -- "is this object NOT flagged 0x100000?": read a flag word through this->0x54 -> +0xC -> +0x23 (default 0x200002 when this->0x54 is null), return 1 when bit 0x100000 is clear.
//
//   uint32_t __thiscall FUN_004347f0(void* this);   // plain RET, no stack argument (callers: `mov ecx,[esi+0x54] ; call`); EAX = 0 or 1, written in full (`mov eax,1` / `xor eax,eax`)
//
//   if (this == 0) return 0;
//   p = [this+0x54];
//   flags = p ? [[p+0xC] + 0x23] : 0x200002;        // an UNALIGNED dword at +0x23 of the object at [p+0xC]
//   return (flags & 0x100000) ? 0 : 1;
//
// Verified in the function lab (tests/lab/FUN_004347f0.cpp): null this, null +0x54, flag bit set / clear, full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004347f0(void* self, void* /*edx*/) {
    if (self == nullptr) return 0u;
    const void* const p = h2::rdp(self, 0x54);
    uint32_t flags;
    if (p != nullptr) {
        const void* const q = h2::rdp(p, 0x0C);
        flags = h2::rd<uint32_t>(q, 0x23);
    } else {
        flags = 0x00200002u;
    }
    return (flags & 0x00100000u) ? 0u : 1u;
}

} // namespace h2::impl
