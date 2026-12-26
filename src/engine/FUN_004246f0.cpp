// FUN_004246f0 -- 0x004246F0 -- static initializer of the global object at 0x006A8330: `mov ecx,0x6A8330 ; jmp 0x00424720` (a tail jump into its constructor).
//
//   uint32_t __thiscall FUN_004246f0(void);      // plain RET, no stack argument (single caller: the CRT static-initializer chain, `call 0x004246F0` at 0x004246E0); EAX = the constructor's EAX
//
//   return 0x00424720(0x006A8330);               // __thiscall, no stack argument, ECX = the ADDRESS of the global object; FUN_00424720 returns that address (`mov eax,ecx` first)
//
// Direct tail jump (not computed): the target's arity is fixed (plain RET, reads only ECX) and it writes the full EAX on its only path, so `return callThis(...)` is exact.
// The global is only passed by address (not accessed here); the constructor writes [0x6A8330+4] and [0x6A8330+0x10].
// Verified in the function lab (tests/lab/FUN_004246f0.cpp; the target is mocked). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004246f0(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00424720, h2::gaddr(0x006A8330));
}

} // namespace h2::impl
