// FUN_005c83a0 -- 0x005C83A0 -- set the first dword of an object to 1.0f (0x3F800000).
//
//   void* __thiscall FUN_005c83a0(void* this);                // plain RET, no stack argument (callers 0x0045574F, 0x0045627E, 0x0045641F, 0x00456D33 `mov ecx,..; call`); EAX = this (all of EAX)
//
//   mov eax,ecx ; [eax] = 0x3F800000 ; ret
//
// Verified in the function lab (tests/lab/FUN_005c83a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005c83a0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x3F800000u);
    return self;
}

} // namespace h2::impl
