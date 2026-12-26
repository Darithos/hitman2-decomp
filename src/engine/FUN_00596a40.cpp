// FUN_00596a40 -- 0x00596A40 -- store three float constants into the packed fields +0x29 / +0x2D / +0x31 of `this` (the tail target of the thunk 0x00596CB0 `add ecx,0x28 ; jmp`, so `this` here is
// the sub-object at +0x28 of a vehicle class; sibling presets: 0x00596A00 and 0x00596A20 write other first values).
//
//   uint32_t __thiscall FUN_00596a40(void* this);       // plain RET, no stack argument; EAX = the CALLER's EAX untouched (the original never writes EAX)
//
//   [this+0x29] = 0x43FA0000 (500.0f);  [this+0x2D] = 0xC3FA0000 (-500.0f);  [this+0x31] = 0xC0800000 (-4.0f);      // raw dword stores at odd (packed) offsets
//   return entryEax;
//
// EAX: no instruction writes EAX, so the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX).
// Convention from the asm (ECX read as the base, plain RET) and from the tail-jump thunk 0x00596CB0 that reaches it with ECX = this+0x28; no direct caller (the thunk jumps here).
// Verified in the function lab (tests/lab/FUN_00596a40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00596a40(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x29, 0x43FA0000u);
    h2::wr<uint32_t>(self, 0x2D, 0xC3FA0000u);
    h2::wr<uint32_t>(self, 0x31, 0xC0800000u);
    return entryEax;
}

} // namespace h2::impl
