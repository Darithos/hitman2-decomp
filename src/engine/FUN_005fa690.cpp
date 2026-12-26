// FUN_005fa690 -- 0x005FA690 -- vtable slot 11 (0x00661684; the others at 0x006616FC, 0x00661C34, 0x00661DD4, 0x00661F84) of the five sibling classes (vtables 0x00661658, 0x006616D0, 0x00661C08, 0x00661DA8, 0x00661F58): "is [this+0x49] non-zero",
// ignoring its one stack argument (FUN_005fa680 calls it with 0).
//
//   uint32_t __thiscall FUN_005fa690(void* this, uint32_t /*unused*/);   // RET 4; EAX = ([this+0x49] & 0xFFFFFF00) | ([this+0x49] != 0)
//
//   mov eax,[ecx+0x49] ; test eax,eax ; setnz al ; ret 4              // setnz writes only AL: bits 8..31 of EAX are those of the loaded dword
//
// Decided from the asm (RET 4) and the only caller shape (FUN_005fa680: `push 0 ; call [eax+0x2C]`, slot 11 of the same classes); there is no direct caller.
// Verified in the function lab (tests/lab/FUN_005fa690.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa690(void* self, void* /*edx*/, uint32_t /*unused*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x49);
    return (v & 0xFFFFFF00u) | (v != 0u ? 1u : 0u);
}

} // namespace h2::impl
