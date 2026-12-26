// FUN_00413c00 -- 0x00413C00 -- vtable slot 70 (0x118) of the class at vtable 0x0063BD78: returns the pointer stored at this+0x1934 (the object that 0x00413C30 deletes).
//
//   void* __thiscall FUN_00413c00(void* this);          // RET (no stack argument); EAX = [this+0x1934] (MOV EAX,[ECX+0x1934]; full EAX)
//
// Used as `p = this->vf70()` by FUN_00414d80 / FUN_00414db0 / FUN_00414de0 (0 stack arguments there too).
// Verified in the function lab (tests/lab/FUN_00413c00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413c00(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x1934);
}

} // namespace h2::impl
