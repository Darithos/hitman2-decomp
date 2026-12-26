// FUN_005c9ff0 -- 0x005C9FF0 -- zstdlib container with a tagged header word at +4: address of the element array that follows the header (0 when the sign bit is clear).
//
//   void* __thiscall FUN_005c9ff0(void* this);           // plain RET, no stack argument (callers inside 0x005C9BA0: `mov ecx,ebx ; call`, EAX = result); ECX read first
//
//   h = [this+4]
//   h >= 0 (signed)          ->  return 0
//   h & 0x40000000           ->  return this + [this+0x10]*4 + 0x14
//   otherwise                ->  return this + 0x10
// EAX AT THE RET: written in full on all three paths.
// Verified in the function lab (tests/lab/FUN_005c9ff0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c9ff0(void* self, void* /*edx*/) {
    const uint32_t h = h2::rd<uint32_t>(self, 4);
    if (static_cast<int32_t>(h) >= 0) return 0u;
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (h & 0x40000000u) return base + h2::rd<uint32_t>(self, 0x10) * 4u + 0x14u;
    return base + 0x10u;
}

} // namespace h2::impl
