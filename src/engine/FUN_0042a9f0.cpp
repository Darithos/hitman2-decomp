// FUN_0042a9f0 -- 0x0042A9F0 -- look a resource up with a 516-byte scratch record and return the record's string pointer (no direct caller, no vtable reference: unreferenced in the exe).
//
//   const char* __thiscall FUN_0042a9f0(void* this, uint32_t a);               // RET 4; ECX is NOT touched by the body and is handed on to 0x0042A9B0 (which reads it first); EAX = 0 or a pointer
//
//   char buf[0x204];                                             // `sub esp,0x204`: the callee fills a whole record in it (R2: the frame room is 0x204 bytes)
//   if (0x0042A9B0(this, a, buf) == 0) return 0;                 // `push eax(&buf) ; push edx(a) ; call` = (a, &buf), RET 8
//   return 0x0042A790(buf);                                      // __thiscall, plain RET: ECX = &buf; returns the string pointer (writes all of EAX on both paths)
//
// Convention decided from the asm only (no caller exists): the function never writes ECX before `call 0x0042A9B0`, whose first instruction is `mov eax,[ecx+4]`, so ECX = this is an input; one
// stack argument, `RET 4`. Both callees write all of EAX on every path (0x0042A9B0: `xor eax,eax` / `mov eax,edi`; 0x0042A790: `mov eax,..` on both branches).
// Verified in the function lab (tests/lab/FUN_0042a9f0.cpp): the mocks fill and log the buffer contents (its stack address differs between the two runs). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0042a9f0(void* self, void* /*edx*/, uint32_t a) {
    alignas(4) uint8_t buf[0x204];
    const uint32_t r = h2::callThis<uint32_t>(0x0042A9B0, self, a, static_cast<void*>(buf));
    if (r == 0u) return nullptr;
    return h2::callThis<void*>(0x0042A790, static_cast<void*>(buf));
}

} // namespace h2::impl
