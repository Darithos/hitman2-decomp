// FUN_005d4d80 -- 0x005D4D80 -- vtable method (slot at 0x00661050): run two argument-less table-clearing helpers one after the other (the second one is a tail jump).
//
//   uint32_t __thiscall FUN_005d4d80(void* this);                    // plain RET, no stack argument; EAX = the second helper's EAX
//
//   call 0x005DF580                    ; clears 200 bytes at 0x006C6EA8 and the dword 0x006C6F70 (`rep stosd`, EAX = 0); reads no ECX/EDX, no stack argument, plain RET
//   jmp  0x005E1470                    ; tail jump: clears 200 bytes at 0x006C6F78 and the dword 0x006C7040 (same shape); its `ret` returns to our caller
//
// Both helpers ignore ECX and EDX (they load ECX with the count themselves), take no stack argument and end in a plain `RET`, so the tail jump is `return callCdecl(...)`: the jump target's
// RET n is fixed (0) and does not depend on a receiver (no computed jump). Each helper writes the full EAX (`xor eax,eax`) on its only path, so there is nothing to preload.
// The lab mocks both helpers at the call/jmp sites (the real ones write globals); the helpers' own memory writes are therefore NOT compared (limit).
// Verified in the function lab (tests/lab/FUN_005d4d80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d4d80(void* /*ecx*/, void* /*edx*/) {
    h2::callCdecl<uint32_t>(0x005DF580);
    return h2::callCdecl<uint32_t>(0x005E1470);
}

} // namespace h2::impl
