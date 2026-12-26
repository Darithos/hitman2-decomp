// ZMovementBase_WantControl -- 0x00457C30 -- the base-class "want control" answer: `mov al,1 ; ret 0xC`. Slot of the ZMovementBase vtables (0x00646634 / 0x00646694) and called
// from the ZHM2MovementGuide override at 0x0052A4F6 (`push eax ; push ecx ; push edx ; mov ecx,esi ; call`), whose own EAX is this function's EAX.
//
//   uint32_t __thiscall ZMovementBase_WantControl(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; `this` and the arguments are not read
//
// EAX AT THE RET: only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | 1. `entryEax` is the caller's EAX (the hook stub copies it into EDX for functions whose second
// parameter is named so). NOT a plain `bool`/`1u`: bits 8..31 are the caller's.
// Verified in the function lab (tests/lab/ZMovementBase_WantControl.cpp), full EAX compared. Not hooked into the game.
// The caller at 0x0052A4F6 pushes three dwords (`push eax ; push ecx ; push edx`) with ECX = this, which agrees with RET 0xC. The vtable slots are the other users.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZMovementBase_WantControl(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
