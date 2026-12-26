// FUN_0041b2f0 -- 0x0041B2F0 -- vtable slot 36 (0x0063C1E8) of the locked heap-wrapper class (vtable 0x0063C158): forward to the inner heap object's `return 0` stub.
//
//   uint32_t __thiscall FUN_0041b2f0(void* this);                      // plain RET; EAX = 0x005F2C00's result, which is `xor eax,eax; ret` = 0 (all of EAX)
//
//   mov ecx,[ecx+0x31]            ; the inner heap object (unaligned dword at this+0x31)
//   jmp 0x005F2C00                ; tail jump to `xor eax,eax; ret` (the folded `return 0` stub that fills vtable slot 15 of ~60 classes)
//
// Tail call: `return callThis<uint32_t>(0x005F2C00, [this+0x31])` (RET 0 callee, no stack argument, it writes all of EAX on its only path, so no preload thunk and no entryEax).
// Convention: reads ECX before writing it, vtable-only.
// Verified in the function lab (tests/lab/FUN_0041b2f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041b2f0(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005F2C00, rdp(self, 0x31));
}

} // namespace h2::impl
