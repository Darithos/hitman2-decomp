// FUN_004243c0 -- 0x004243C0 -- (enginedatabase.cpp, a guess from the tracked row before it) virtual method: clear the dword at this+0xCC. Referenced only as slot 2
// of the vtable 0x0063F570 (dword 0x0063F578; slot = (0x0063F578 - 0x0063F570) / 4, the vtable the constructor 0x004243A0 stores into [this], which also zeroes
// this+0xCC). No direct call / jump to it.
//
//   void __thiscall FUN_004243c0(void* this);  // plain RET, no stack argument; ECX read first (the receiver)
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Size 11 = `mov dword ptr [ecx+0xCC],0` (10) + `ret` (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_004243c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004243c0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0xCC, 0u);
    return entryEax;
}

} // namespace h2::impl
