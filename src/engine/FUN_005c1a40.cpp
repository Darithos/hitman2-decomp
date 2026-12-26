// FUN_005c1a40 -- 0x005C1A40 -- zero two dwords: a container's first two fields (the pointer / count pair), `this->0 = this->4 = 0`.
//
//   void* __thiscall FUN_005c1a40(void* this);                // plain RET, no stack argument (callers 0x0042A124/0x0042A175 `mov ecx,..; call`, 0x005C77F4); EAX = this (all of EAX)
//
//   mov eax,ecx ; [eax] = 0 ; [eax+4] = 0 ; ret              // EDX untouched
//
// Verified in the function lab (tests/lab/FUN_005c1a40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005c1a40(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    return self;
}

} // namespace h2::impl
