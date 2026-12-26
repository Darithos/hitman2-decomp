// FUN_005b3300 -- 0x005B3300 -- forwarder: call 0x005FCD20 on the sub-object pointer stored at this+4, passing the first argument in EDX and the other two on the stack.
//
//   uint32_t __thiscall FUN_005b3300(void* this, uint32_t a0, uint32_t a1, uint32_t a2);   // RET 0xC; caller 0x00405D2C in Read: `push 1 ; push edi ; push ebp ; mov ecx,esi ; call`, EAX tested by the caller
//
//   return 0x005FCD20(ECX = [this+4], EDX = a0, stack: a1, a2);      // register convention: ECX and EDX are inputs, two stack arguments, the callee pops them (RET 8)
//
// The original loads `eax,[esp+0xC]` (= a2) and `edx,[esp+8]` (= a1), pushes eax then edx (a2 first, so [esp] = a1 and [esp+4] = a2) and then reloads EDX from [esp+0xC] = the ENTRY
// [esp+4] = a0. EAX AT THE RET: the result of 0x005FCD20, which writes all of EAX on every path (`mov eax,1`, `xor eax,eax` or the result of 0x005FCDC0, which also ends in
// `mov eax,1` / `xor eax,eax`); so the callee-EAX rule needs no preload. The call is not a plain __thiscall (EDX is an input): it is a __fastcall with two stack arguments.
// Verified in the function lab (tests/lab/FUN_005b3300.cpp; the callee is mocked and logs ECX and EDX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3300(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    typedef uint32_t(__fastcall * Fn)(const void* ecx, uint32_t edx, uint32_t s1, uint32_t s2);
    return reinterpret_cast<Fn>(h2::resolveCall(0x005FCD20))(h2::rdp(self, 4), a0, a1, a2);
}

} // namespace h2::impl
