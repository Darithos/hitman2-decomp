// FUN_005df140 -- 0x005DF140 -- SEH unwind helper (data/unwind funclet callers 0x00638CFE, 0x00638D13): free the buffer a vector/string object points at: `free(this->[+0])`.
// Same body as FUN_005df150 (two copies, different callers).
//
//   uint32_t __thiscall FUN_005df140(void* this);           // plain RET, no stack argument; EAX = the result of 0x005F4400 (all of EAX)
//
//   return 0x005F4400([this+0]) ;                            // __cdecl (the stub's `pop ecx` removes the argument): the script VM's free; ECX is clobbered by the pop (not an output)
//
// Callee-EAX: 0x005F4400 starts with `mov eax,[0x006643CC]` (a full write at entry), so the callee result is what the caller gets: no preload thunk needed.
// Verified in the function lab (tests/lab/FUN_005df140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005df140(void* self, void* /*edx*/) {
    return h2::callCdecl<uint32_t>(0x005F4400, h2::rd<uint32_t>(self, 0));
}

} // namespace h2::impl
