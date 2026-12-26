// FUN_00598bc0 -- 0x00598BC0 -- initialise the header fields of a path-context object (zpathfinder3.cpp): store the argument at +0x44, clear +0x49 (dword) and +0x48 (byte).
//
//   void* __thiscall FUN_00598bc0(void* this, uint32_t a1);          // RET 4; EAX = this (`mov eax,ecx` first, never rewritten)
//
//   [this+0x44] = a1 ; [this+0x49] = 0 (dword, unaligned: bytes 0x49..0x4C) ; [this+0x48] = 0 (byte) ; return this ;
//
// Callers: the context constructors 0x00598BE0 / 0x00598C20 / 0x00598C60 (and 0x005A08B0). No calls, no globals.
// Verified in the function lab (tests/lab/FUN_00598bc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598bc0(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x44, a1);
    h2::wr<uint32_t>(self, 0x49, 0u);
    h2::wr<uint8_t>(self, 0x48, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
