// FUN_00459480 -- 0x00459480 -- constructor body of a class of zmovement.cpp: runs the base constructor 0x00458720(this, a1, a2) (__thiscall, two stack arguments, RET 8), clears a block of
// fields, stores the class vtable 0x00646758 into [this] and marks this+0x474 with -1.0f (0xBF800000).
//
//   void* __thiscall FUN_00459480(void* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00458720(this, a1, a2);                  // push a2 ; push a1 ; ecx = this  (a1 is the first C argument = the last pushed)
//   [this+0x454] = 0 ; byte [this+0x478] = 0 ; byte [this+0x488] = 0 ; [this+0x450] = 0 ; [this+0x44C] = 0 ; byte [this+0x489] = 0 ;
//   [this] = 0x00646758 ; [this+0x474] = 0xBF800000 ; [this+0x464] = [this+0x468] = [this+0x46C] = 0 ;
//   return this;
//
// The callee's result is not used (EAX is overwritten by `xor eax,eax`). Only vtable data references (no direct caller): the convention comes from the asm (ECX = this, two stack arguments, RET 8).
// Verified in the function lab (tests/lab/FUN_00459480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00459480(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00458720, self, a1, a2);
    h2::wr<uint32_t>(self, 0x454, 0u);
    h2::wr<uint8_t>(self, 0x478, 0);
    h2::wr<uint8_t>(self, 0x488, 0);
    h2::wr<uint32_t>(self, 0x450, 0u);
    h2::wr<uint32_t>(self, 0x44C, 0u);
    h2::wr<uint8_t>(self, 0x489, 0);
    h2::wr<uint32_t>(self, 0, 0x00646758u);
    h2::wr<uint32_t>(self, 0x474, 0xBF800000u);
    h2::wr<uint32_t>(self, 0x464, 0u);
    h2::wr<uint32_t>(self, 0x468, 0u);
    h2::wr<uint32_t>(self, 0x46C, 0u);
    return self;
}

} // namespace h2::impl
