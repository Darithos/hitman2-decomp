// FUN_0053e350 -- 0x0053E350 -- setter (infodisplay.cpp; referenced only from the vtable dword at 0x0065AE1C): store the INVERTED boolean argument at this+0x123.
//
//   uint32_t __thiscall FUN_0053e350(void* this, bool a1);     // RET 4; EAX = (entry EAX & 0xFFFFFF00) | (a1 == 0)   (`mov al,..` / `setz al`: only AL is written)
//
//   al = (uint8_t)a1 == 0 ? 1 : 0;   // `mov al,[esp+4] ; test al,al ; setz al`: only the low byte of the stack argument is read
//   this->0x123 = al;                // `mov [ecx+0x123],al`
//   return (entryEax & 0xFFFFFF00) | al;
//
// EAX: the function never writes EAX bits 8..31 (R1), so the caller's EAX comes back there: `entryEax` (the hook stub copies the caller's EAX into EDX).
// Convention from the asm: ECX is read (never written) as `this`, one stack argument, `ret 4`; no direct caller (vtable slot only).
// Verified in the function lab (tests/lab/FUN_0053e350.cpp, original entered through lab::EaxThunk, full EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0053e350(void* self, uint32_t entryEax, uint32_t a1) {
    const uint32_t al = (static_cast<uint8_t>(a1) == 0) ? 1u : 0u;
    h2::wr<uint8_t>(self, 0x123, static_cast<uint8_t>(al));
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
