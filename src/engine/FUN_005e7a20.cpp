// FUN_005e7a20 -- 0x005E7A20 -- SDL engine: free the block `[this]` points at: `return 0x005F4400([this])` (operator_delete-like helper).
//
//   uint32_t __thiscall FUN_005e7a20(void* this);       // plain RET, no stack argument; its callers are the SEH unwind funclets 0x006396B1 / 0x00639701 / 0x00639751 (`add ecx,0x42 ; jmp 0x005E7A20`)
//
//   mov eax,[ecx] ; push eax ; call 0x005F4400 ; pop ecx ; ret
// 0x005F4400 is __cdecl (plain RET, the caller pops: `pop ecx`), one stack argument; it writes EAX first thing (`mov eax,[0x006643CC]`), so the original's EAX at the RET is the
// callee's EAX and the entry EAX plays no role: `return` the call's result.
// Verified in the function lab (tests/lab/FUN_005e7a20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e7a20(void* self, void* /*edx*/) {
    return h2::callCdecl<uint32_t>(0x005F4400, h2::rd<uint32_t>(self, 0));
}

} // namespace h2::impl
