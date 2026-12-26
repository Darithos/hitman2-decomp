// FUN_00528820 -- 0x00528820 -- constructor of the base class of the ZHITMAN2 control helpers (vtable 0x0065962C; derived constructors FUN_00528C30, FUN_00528D40, FUN_00529190 call it): clear
// three members, store the owner, set the vtable and a float 1.0.
//
//   void* __thiscall FUN_00528820(void* this, uint32_t owner);     // RET 4; EAX = this (`mov eax,ecx` first, never rewritten: all of EAX)
//
//   this->[8] = 0; this->[0xC] = 0; this->[0x10] = 0; this->[0] = 0x0065962C; this->[4] = owner; this->[0x14] = 0x3F800000 (1.0f);
//   return this;
//
// The derived constructors keep EDX = this across the call (`mov edx,ecx ; call 0x00528820 ; mov [edx],vtable`): this function does not touch EDX (a hook of it must preserve EDX).
// Verified in the function lab (tests/lab/FUN_00528820.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00528820(void* self, void* /*edx*/, uint32_t owner) {
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x0065962Cu);
    h2::wr<uint32_t>(self, 0x04, owner);
    h2::wr<uint32_t>(self, 0x14, 0x3F800000u);
    return self;
}

} // namespace h2::impl
