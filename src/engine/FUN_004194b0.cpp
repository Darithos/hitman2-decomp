// FUN_004194b0 -- 0x004194B0 -- (sysinterfacewintel.cpp) reset method: zero the dwords at +0x0C, +0x10, +0x04, +0x08, +0x14, +0x18, +0x1C, +0x3C, +0x28, +0x38, +0x44,
// +0x1FA0, +0x1FA4 (in that order), then tail-call its own virtual slot 59 (+0xEC, no stack argument).
//
//   uint32_t __thiscall FUN_004194b0(void);   // plain RET, no stack argument; ECX = this read first; referenced from vtable slot 0x0063BFA8 (table 0x0063BEC0)
//
// The original guards six of the stores with `if (&field != &local)` (the address of its own `push ecx` frame slot: an inlined self-assignment check of a
// zero-initialised temporary); a field of `this` never is that stack slot, so the stores are unconditional here (the `je`s are never taken: every instruction still
// executes). EAX AT THE RET: the result of vf59 (`call [eax+0xEC] ; pop ecx ; ret`). Callee-EAX rule: vf59 is called through a naked thunk that enters it with
// EAX = the vtable pointer, as the original does (`mov eax,[ecx] ; call [eax+0xEC]`). vf59 pops nothing: the original's `pop ecx ; ret` right after the call
// restores its frame only if ESP is unchanged by the call.
// Verified in the function lab (tests/lab/FUN_004194b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// __fastcall(this): ECX = this, EAX = [this] (the vtable), EDX = 0 on entry to vf59, as in the original; returns vf59's EAX.
__declspec(naked) uint32_t __fastcall FUN_004194b0_Vf59(void* /*self*/) {
    __asm {
        xor  edx, edx                           // the original enters vf59 with EDX = 0 (its `xor edx,edx` store source)
        mov  eax, dword ptr [ecx]
        jmp  dword ptr [eax + 0ECh]
    }
}
} // namespace

uint32_t __fastcall FUN_004194b0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x3C, 0u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x38, 0u);
    h2::wr<uint32_t>(self, 0x44, 0u);
    h2::wr<uint32_t>(self, 0x1FA0, 0u);
    h2::wr<uint32_t>(self, 0x1FA4, 0u);
    return FUN_004194b0_Vf59(self);
}

} // namespace h2::impl
