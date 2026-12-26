// FUN_0044c020 -- 0x0044C020 -- destructor-chain step: store the vtable pointer 0x00645018 into [this] and tail-jump to 0x00455150.
//
//   uint32_t __thiscall FUN_0044c020(void* this);        // plain RET, no stack argument (the target 0x00455150 is RET [0], reads ECX first); EAX = the target's EAX
//
//   mov dword ptr [ecx],0x00645018 ; jmp 0x00455150
// Convention from the asm (ECX is stored through, the tail target is a plain-RET thiscall) and the callers: ~ZProjectMarks (0x0044C003: `call 0x44c020 ; test byte ptr [esp+8],1`) and the three thunks 0x0044D540 / 0x0044D7A0 / 0x0044DDF0 (tail `jmp 0x44C020`).
// EAX AT THE RET: the target's. The chain 0x00455150 -> ... ends in code that overwrites EAX on every path before its `ret` (0x0043BB50: `mov eax,[g]` / `mov eax,[ecx+0x3c]` / the
// result of 0x005BDA30 after the last EAX load; it never returns the entry EAX), so the entry EAX of this thunk cannot reach the caller and a plain call returns exactly what the
// tail jump would: `return callThis(0x00455150, this)`. (R4: a direct `jmp 0xADDR` is a tail call; R9 concerns computed jumps only.)
// Verified in the function lab (tests/lab/FUN_0044c020.cpp): the target is mocked (full random EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0044c020(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x00645018u);
    return h2::callThis<uint32_t>(0x00455150, self);
}

} // namespace h2::impl
