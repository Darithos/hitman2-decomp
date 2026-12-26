// FUN_00425c10 -- 0x00425C10 -- eventlist.cpp: virtual setter, sets the byte flag at this+0x50 to 1.
//
//   uint32_t __thiscall FUN_00425c10(void* this);   // plain RET, no stack arguments; EAX = the CALLER's EAX (never written)
//
//   mov byte ptr [ecx+0x50],1
//   ret
//
// Referenced only as slot 10 of the vtable 0x0063F598 (dword at 0x0063F5C0; slot counted from 0x0063F598, the address the constructor 0x004259C0 and the destructor
// 0x00425C00 store into [this]); no direct caller, no immediate in .text. The class has no name in data/classes.json. Convention: reads ECX first, plain RET with no
// stack read = __thiscall without stack arguments.
// EAX: the original never writes EAX, so the second parameter is entryEax (the hook stub copies the caller's EAX into EDX) and is returned unchanged.
// Verified in the function lab (tests/lab/FUN_00425c10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00425c10(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x50, 1);
    return entryEax;
}

} // namespace h2::impl
