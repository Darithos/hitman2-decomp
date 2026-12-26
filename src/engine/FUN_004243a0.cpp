// FUN_004243a0 -- 0x004243A0 (19 bytes) -- reset an object to the vtable 0x0063F570 and clear its dword at +0xCC; returns this.
//
//   void* __thiscall FUN_004243a0(void* this);          // plain RET, no stack argument; EAX = this (`mov eax,ecx` first)
//
//   mov eax,ecx ; mov dword ptr [eax],0x0063F570 ; mov dword ptr [eax+0xCC],0 ; ret
//
// Reference (census r1225): the only one is the tail jump of the untracked 0x0041BAB0 (`mov ecx,0x006A8370 ; jmp 0x004243A0`), so ECX = this
// (a global object there); thiscall, no stack argument (nothing is read from the stack, plain RET). No globals touched here (the object pointer
// arrives in ECX), no calls, no x87.
// Verified in the function lab (tests/lab/FUN_004243a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_004243a0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x0063F570u);     // the vtable
    h2::wr<uint32_t>(self, 0xCC, 0u);
    return self;
}

} // namespace h2::impl
