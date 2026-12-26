// FUN_00425c30 -- 0x00425C30 -- eventlist.cpp: virtual getter, returns the byte flag at this+0x50 (set by slot 10 0x00425C10, cleared by slot 11 0x00425C20).
//
//   uint8_t __thiscall FUN_00425c30(void* this);    // plain RET, no stack arguments; AL = [this+0x50], EAX bits 8..31 = the CALLER's EAX
//
//   mov al,byte ptr [ecx+0x50]
//   ret
//
// Referenced only as slot 12 of the vtable 0x0063F598 (dword at 0x0063F5C8; slot counted from 0x0063F598, the address the constructor 0x004259C0 and the destructor
// 0x00425C00 store into [this]); no direct caller, no immediate in .text. The class has no name in data/classes.json. Convention: reads ECX first, plain RET with no
// stack read = __thiscall without stack arguments.
// EAX: only AL is written, so the second parameter is entryEax (the hook stub copies the caller's EAX into EDX): EAX = (entryEax & 0xFFFFFF00) | byte.
// Verified in the function lab (tests/lab/FUN_00425c30.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00425c30(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0x50);
}

} // namespace h2::impl
