// FUN_005287b0 -- 0x005287B0 -- getter: is the member at +0x10 non-null? (sole caller 0x0051C299 in FUN_0051C240 `mov ecx,[esi+0x108c] ; call ; mov bl,al`.)
//
//   uint32_t __thiscall FUN_005287b0(void* this);     // plain RET, no stack argument; EAX = (v & 0xFFFFFF00) | (v != 0), v = this->[0x10]
//
//   mov eax,[ecx+0x10] ; test eax,eax ; setnz al ; ret      -> `setnz al` replaces only AL, bits 8..31 stay the loaded value's (declared uint32_t, not bool)
//
// Verified in the function lab (tests/lab/FUN_005287b0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005287b0(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x10);
    return (v & 0xFFFFFF00u) | (v != 0u ? 1u : 0u);
}

} // namespace h2::impl
