// FUN_005c9fd0 -- 0x005C9FD0 -- zstdlib container with a tagged header word at +4: the value at +0xC when the header's sign bit (bit 31) is set, else 0.
//
//   uint32_t __thiscall FUN_005c9fd0(void* this);        // plain RET, no stack argument (callers inside 0x005C9BA0: `mov ecx,ebx ; call`, EAX = result); ECX read first
//
//   h = [this+4] ; if (h >= 0 as signed) return 0 ; return [this+0xC] ;
// (the `test eax,0x40000000` after the sign test only sets flags nobody reads; the `mov eax,[ecx+0xc]` that follows does not touch flags.)
// EAX AT THE RET: written in full on both paths (`xor eax,eax` / `mov eax,[ecx+0xc]`).
// Verified in the function lab (tests/lab/FUN_005c9fd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c9fd0(void* self, void* /*edx*/) {
    if (h2::rd<int32_t>(self, 4) >= 0) return 0u;
    return h2::rd<uint32_t>(self, 0xC);
}

} // namespace h2::impl
