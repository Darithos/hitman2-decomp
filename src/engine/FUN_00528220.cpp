// FUN_00528220 -- 0x00528220 -- constructor of a class with vtable 0x00659624 (a ZHITMAN2-owned helper; sole caller 0x00511AAA in ZHITMAN2 `mov ecx,eax ; push esi ; call`): clear the members,
// store the owner argument, set the vtable.
//
//   void* __thiscall FUN_00528220(void* this, uint32_t owner);     // RET 4; EAX = this (`mov eax,ecx` first, never rewritten: all of EAX)
//
//   this->[0x20] = 0; this->[0] = 0x00659624; this->[4] = owner; this->[8] = 0; this->[0x10] = 0; this->[0x20] = 0; this->[0x14] = 0; this->[0x18] = 0; this->[0x1C] = 0;
//   return this;
//
// (the original stores [0x20] twice; no call in between, so one store is the same observable result). Fields +0x0C is not touched.
// Verified in the function lab (tests/lab/FUN_00528220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00528220(void* self, void* /*edx*/, uint32_t owner) {
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00659624u);
    h2::wr<uint32_t>(self, 0x04, owner);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    return self;
}

} // namespace h2::impl
