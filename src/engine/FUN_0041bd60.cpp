// FUN_0041bd60 -- 0x0041BD60 -- clear two list fields: this->0xA04 = 0 ; this->0xA0C = 0 (the head and the count of the list unlinked by FUN_0041bcb0).
//
//   uint32_t __thiscall FUN_0041bd60(void* this);       // plain RET, no stack argument (single caller: 0x00422E15 in FreeRoutsLists); EAX = 0 (`xor eax,eax`, all of EAX)
//
// Verified in the function lab (tests/lab/FUN_0041bd60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041bd60(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0xA04, 0u);
    h2::wr<uint32_t>(self, 0xA0C, 0u);
    return 0u;
}

} // namespace h2::impl
