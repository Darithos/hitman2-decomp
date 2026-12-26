// FUN_005bdba0 -- 0x005BDBA0 -- does the resource behind this object have a non-null +8 field? (this->0x54 -> +0x10 -> +8 non-zero)
//
//   uint32_t __thiscall FUN_005bdba0(void* this);        // plain RET, no stack argument; EAX = 1 or 0 (the FULL EAX: `mov eax,1` / `xor eax,eax`)
//
//   a = this->0x54;  if (a == 0) return 0;  b = a->0x10;  if (b == 0) return 0;  return b->0x8 != 0;      // each link is tested, the last field only for non-zero
//
// Convention from the asm (ECX read first, plain RET) and the callers (FreeEvents 0x0043E386, ActivateEvents 0x0043BA09, ...: nothing pushed): __thiscall, no stack arguments.
// Verified in the function lab (tests/lab/FUN_005bdba0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bdba0(void* self, void* /*edx*/) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x54);
    if (a == 0u) return 0u;
    const uint32_t b = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0x10);
    if (b == 0u) return 0u;
    if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(b)), 0x8) == 0u) return 0u;
    return 1u;
}

} // namespace h2::impl
