// FUN_005cabf0 -- 0x005CABF0 -- setter: store the argument in the (unaligned) dword at this+9 and return it.
//
//   uint32_t __thiscall FUN_005cabf0(void* this, uint32_t a);   // RET 4 (callers 0x004B5D6F, 0x004F3F33 in Load: `push eax ; mov ecx,ebx ; call`; EAX unused there)
//
//   [this+9] = a ; return a ;                                   // `mov eax,[esp+4] ; mov [ecx+9],eax ; ret 4`
// EAX AT THE RET: the argument, in full.
// Verified in the function lab (tests/lab/FUN_005cabf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cabf0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 9, a);
    return a;
}

} // namespace h2::impl
