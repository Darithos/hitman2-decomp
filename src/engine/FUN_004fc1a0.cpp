// FUN_004fc1a0 -- 0x004FC1A0 -- a vtable method shared by 18 CLevelControl subclasses (identical-code-folded; data refs 0x006550D0, 0x006551D0, ... 0x00656A08): ignore the argument
// and return 2 (a default CLevelControl::GetCharacterType: ECharacterType 2).
//
//   uint32_t __thiscall FUN_004fc1a0(void* this, uint32_t id);     // RET 4; EAX = 2 (`mov eax,2`, all of EAX); ECX and the argument are not read
//
// No direct caller (vtable slots only): the convention comes from the asm (`ret 4` = one stack argument popped).
// Verified in the function lab (tests/lab/FUN_004fc1a0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_004fc1a0(void* /*self*/, void* /*edx*/, uint32_t /*id*/) {
    return 2u;
}

} // namespace h2::impl
