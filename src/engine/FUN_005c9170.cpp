// FUN_005c9170 -- 0x005C9170 -- set two dwords to 1.0f: `this->4 = this->0 = 1.0f` (a 2-float "one" vector).
//
//   void* __thiscall FUN_005c9170(void* this);                // plain RET, no stack argument (caller 0x0045E390 `mov ecx,..; call`); EAX = this (all of EAX)
//
//   mov eax,ecx ; [eax+4] = 0x3F800000 ; [eax] = 0x3F800000 ; ret
//
// Verified in the function lab (tests/lab/FUN_005c9170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005c9170(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 4, 0x3F800000u);
    h2::wr<uint32_t>(self, 0, 0x3F800000u);
    return self;
}

} // namespace h2::impl
