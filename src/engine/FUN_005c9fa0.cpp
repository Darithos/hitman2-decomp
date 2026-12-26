// FUN_005c9fa0 -- 0x005C9FA0 -- zstdlib container with a tagged header word at +4: address of the payload (inline at this+8, or this + [this+8] for the tagged forms).
//
//   void* __thiscall FUN_005c9fa0(void* this);           // plain RET, no stack argument (callers inside 0x005C9BA0: `mov ecx,eax ; call`, EAX = result); ECX read first
//
//   tag = [this+4] & 0xC0000000
//   tag in {0x40000000, 0x80000000, 0xC0000000}  ->  return this + [this+8]
//   otherwise                                    ->  return this + 8
// EAX AT THE RET: written in full on both paths (`lea eax,[ecx+8]` / `add eax,ecx`).
// Verified in the function lab (tests/lab/FUN_005c9fa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c9fa0(void* self, void* /*edx*/) {
    const uint32_t tag = h2::rd<uint32_t>(self, 4) & 0xC0000000u;
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (tag == 0x40000000u || tag == 0x80000000u || tag == 0xC0000000u)
        return h2::rd<uint32_t>(self, 8) + base;
    return base + 8u;
}

} // namespace h2::impl
