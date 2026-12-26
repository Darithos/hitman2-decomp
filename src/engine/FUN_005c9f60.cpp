// FUN_005c9f60 -- 0x005C9F60 -- zstdlib container with a tagged header word at +4: number of bytes of payload (header word minus the fixed header, or the stored length).
//
//   uint32_t __thiscall FUN_005c9f60(void* this);        // plain RET, no stack argument (caller 0x005C9DEF: `mov ecx,esi ; call`, EAX = result); ECX read first
//
//   h = [this+4] ; tag = h & 0xC0000000
//   tag in {0x40000000, 0x80000000, 0xC0000000}  ->  return (h & 0x3FFFFFFF) - [this+8]
//   otherwise (tag 0)                            ->  return h - 8
// EAX AT THE RET: written in full on both paths (`add eax,-8` / `sub eax,edx`).
// Verified in the function lab (tests/lab/FUN_005c9f60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c9f60(void* self, void* /*edx*/) {
    const uint32_t h = h2::rd<uint32_t>(self, 4);
    const uint32_t tag = h & 0xC0000000u;
    if (tag == 0x40000000u || tag == 0x80000000u || tag == 0xC0000000u)
        return (h & 0x3FFFFFFFu) - h2::rd<uint32_t>(self, 8);
    return h - 8u;
}

} // namespace h2::impl
