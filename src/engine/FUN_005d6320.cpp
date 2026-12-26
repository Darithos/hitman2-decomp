// FUN_005d6320 -- 0x005D6320 -- SDL script engine allocation helper: allocate a1 bytes unless a1 is 0.
//
//   uint32_t __stdcall FUN_005d6320(uint32_t a1);          // RET 4; ECX is NOT read (a __thiscall-looking free function: callers 0x005DC216, 0x005DDDEF, ... load ECX for their own use);
//                                                          //   the callers use the result (FUN_005dc180: `call 0x005D6320 ; lea ecx,[eax+8]`)
//   if (a1 == 0) return 0;                                 // EAX = 0 (`mov eax,[esp+4]` = 0, then `ret 4`)
//   return 0x005C9380(a1);                                 // `mov [esp+4],eax ; jmp 0x005C9380`: a direct tail jump with the argument in place; the target is __stdcall (RET 4) and writes EAX
//                                                          //   at its first instruction (`mov eax,[0x6643CC]`), so the callee's EAX is the whole result
//
// Direct tail jump (constant target, arity known from its `RET 4`): written as a call; it pops the argument it was given, this function pops its own (RET 4) -- the same stack effect.
// ECX / EDX reach the target untouched in the original; the target ignores both (it overwrites ECX first and never reads EDX).
// Verified in the function lab (tests/lab/FUN_005d6320.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d6320(void* /*ecx*/, void* /*edx*/, uint32_t a1) {
    if (a1 == 0u) return 0u;
    return h2::callStd<uint32_t>(0x005C9380, a1);
}

} // namespace h2::impl
